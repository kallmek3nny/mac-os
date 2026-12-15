// SPDX-License-Identifier: MIT
#include "IntelGtBlitPlan.hpp"
#include <cassert>
#include <cstdio>
#include <cstring>
#include <initializer_list>

using namespace IntelGtConnection;

static void testTransfers() {
    // The two synthetic handles deliberately differ from their list indices.
    U32 list[98]={2,0,1,0x80000188,3,0,0,228,4,4};
    list[10]=32;
    list[32]=31;
    list[54]=9;
    list[76]=8;
    list[60]=list[82]=65536;
    list[72]=list[94]=0x15;
    U32 commands[]={
        0x10000,28,0,0,0,0,0,
        0x30002,48,0,16,0x73737373,16384,192,4,0,0,512,1,
        0x30003,112,0,0,0,0,0,0,16,24,64,4096,2,4096,384,4096,2,4096,0x143,0x10000,
        0,0,0,0,0,0,4096,1,
        0x10001,40,0,56,1,0,0,0,0,0
    };
    static_assert(sizeof(commands)==228,"captured fill and copy");
    auto sizeOf=[](U32 id) { return (id==8 || id==9) ? 65536u : 0u; };
    BlitPlan plan={};
    auto decode=[&]() { return planBlits(list,sizeof(list),commands,sizeof(commands),sizeOf,plan); };
    assert(decode() && plan.count==2);
    const auto &fill=plan.ops[0], &copy=plan.ops[1];
    assert(!fill.src.id && fill.dst.id==9 && fill.dst.offset==192 && fill.fill==0x73737373 && fill.length==2048);
    assert(copy.src.id==9 && copy.src.offset==64 && copy.dst.id==8 && copy.dst.offset==384 && copy.length==4096);
    for (unsigned cut=0;cut<sizeof(commands);++cut)
        assert(!planBlits(list,sizeof(list),commands,cut,sizeOf,plan) && !plan.count);
    for (unsigned cut=0;cut<sizeof(list);++cut)
        assert(!planBlits(list,cut,commands,sizeof(commands),sizeOf,plan));
    auto refuse=[&](U32 &field, U32 bad) {
        const auto original=field;
        field=bad;
        assert(!decode() && !plan.count);
        field=original;
    };
    refuse(list[8],~0u);
    refuse(list[94],0x14);
    refuse(list[76],9);
    refuse(list[76],91);
    refuse(list[82],65535);
    refuse(commands[10],8);
    refuse(commands[19],0x40002);
    refuse(commands[20],~0u);
    refuse(commands[28],25);
    refuse(commands[33],65536-4096+4);
    refuse(commands[46],0xffffffff);
    refuse(commands[49],19); // extra vendor batch at end of an otherwise recognized list
    commands[33]=65536-4096;
    assert(decode());
    unsigned char raw[IntelRequestBytes]={};
    ResourceRequest r{};
    r.shape=0x01000101; r.options=0x470; r.length=PoolBytes;
    auto parse=[&]() {
        std::memcpy(raw,&r,sizeof(r));
        ResourceRequest out={};
        return parseResource(raw,sizeof(raw),out);
    };
    assert(parse());
    r.length++;
    assert(!parse());
    r.length=Page; r.external=1;
    assert(!parse());
    r.external=0; r.kind=0x82;
    assert(!parse());
    r.kind=0; r.shape=0x04000101; r.options=0x430;
    assert(parse() && !parseResource(raw,sizeof(raw)-1,r));
    std::puts("PASS blit ranges, resource ownership, partial streams and allocation bounds");
}

int main() {
    testTransfers();
    alignas(Page) SharedPages pages;
    alignas(Page) U32 stamps[Page/sizeof(U32)];
    std::memset(&pages,0x77,sizeof(pages));
    assert(!initialize(Shared,&pages,sizeof(pages)-1) && pages.records[0]==0x77);
    assert(!initialize(Queue,&pages,sizeof(pages)));
    assert(!initialize(Device,nullptr,Page));
    assert(initialize(Device,stamps,sizeof(stamps)) && !stamps[0]);
    assert(initialize(Shared,&pages,sizeof(pages)));
    assert(pages.capacity==1024 && pages.consumed==1 && pages.produced==1);
    assert(!pages.records[RingBytes-1] && !pages.state[0]);
    const Client device{Device,101,reinterpret_cast<U64>(stamps),sizeof(stamps),0,false};
    const Client shared{Shared,102,reinterpret_cast<U64>(&pages),sizeof(pages),0,false};
    Client queue{Queue,103,0,0,0,false};
    Events events{};
    assert(call(device,2,nullptr,0,&events,sizeof(events))==Result::Success);
    assert(events.count==1 && events.stamps==device.userBase && events.offsets[0]==0);
    for (Client bad : {device,shared}) {
        const Client original=bad;
        bad.userBase=~U64(Page-1);
        assert(!ready(bad));
        bad.userBase=original.userBase+4;
        assert(!ready(bad));
        bad=original;
        --bad.bytes;
        assert(!ready(bad));
        bad=original;
        bad.id=0;
        assert(!ready(bad));
    }
    SharedInfo info{};
    assert(call(shared,9,nullptr,0,&info,sizeof(info))==Result::Success);
    assert(info.state==reinterpret_cast<U64>(pages.state));
    assert(call(device,9,nullptr,0,&info,sizeof(info))==Result::Invalid);
    assert(call(shared,9,&info,sizeof(info),nullptr,0)==Result::Invalid);
    Ring ring{};
    assert(call(shared,10,nullptr,0,&ring,sizeof(ring))==Result::Success);
    assert(ring.consumer==shared.userBase && ring.producer==reinterpret_cast<U64>(&pages.produced) &&
           ring.records==reinterpret_cast<U64>(pages.records));
    assert(call(shared,11,nullptr,0,nullptr,0)==Result::Unsupported);
    assert(call(device,10,nullptr,0,&ring,sizeof(ring))==Result::Unsupported);
    U32 hw[162]={};
    assert(call(device,0x18,nullptr,0,hw,sizeof(hw))==Result::Success);
    assert(hw[0]==1 && hw[2]==0x9a688086u && hw[5]==16 && hw[18]==1 && hw[20]==1);
    assert(call(shared,0x18,nullptr,0,hw,sizeof(hw))==Result::Unsupported);
    assert(call(device,0x101,nullptr,0,hw,16)==Result::Unsupported);
    assert(call(shared,0x101,nullptr,0,hw,16)==Result::Success && !hw[0] && !hw[2]);
    QueueInfo request{};
    U64 result=0xcccccccc;
    assert(!registerCompletion(queue,0,3) && !connect(queue,device) && !connect(queue,queue));
    assert(connect(queue,shared) && !connect(queue,shared));
    assert(call(queue,5,&request,sizeof(request),&result,sizeof(result))==Result::Unavailable);
    assert(!registerCompletion(queue,1,3) && !registerCompletion(queue,0,2));
    assert(registerCompletion(queue,0,3) && !registerCompletion(queue,0,3));
    assert(call(queue,5,&request,sizeof(request)-1,&result,8)==Result::Invalid);
    assert(call(queue,5,&request,sizeof(request),&result,7)==Result::Invalid);
    assert(call(queue,1,&request,sizeof(request),&result,8)==Result::Unsupported);
    assert(result==0xcccccccc);
    assert(call(queue,5,&request,sizeof(request),&result,8)==Result::Success && result==queue.id);
    // Refusals leave the entire output unchanged, including the partially valid prefix.
    unsigned char output[608];
    for (unsigned i=0;i<=sizeof(output);++i) {
        if (i==sizeof(Events)) continue;
        std::memset(output,0x89,sizeof(output));
        assert(call(device,2,nullptr,0,output,i)==Result::Invalid);
        for (auto b : output) assert(b==0x89);
    }
    std::puts("PASS connection layouts, stamp/ring ownership, queue order, unsupported work and reply lengths");
}
