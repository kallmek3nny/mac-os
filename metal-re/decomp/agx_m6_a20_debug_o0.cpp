/* Instruction-matching -O0 pure-raw C++ decompilation of AGX::DebuggerSupport,
 * llvm::AGX3 packed unsigned integer types (uint4/uint9/uint17/uint48), and
 * libc++ container/alignment helpers shared bit-for-bit across Apple Silicon
 * M6 (AGXMetalG18G) and A20 Pro (AGXMetalG19P).
 */

using uint8_t = unsigned char;
using uint16_t = unsigned short;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

namespace AGX {
namespace DebuggerSupport {

class RegAllocator16;

class Reg64 {
public:
    bool active;          /* +0x00 */
    RegAllocator16 *alloc;/* +0x08 */
    int reg;              /* +0x10 */

    Reg64();
    void Init(RegAllocator16 *a, int r);
    void Destroy();
    int GetReg0();
    int GetReg1();
    int GetReg2();
    int GetReg3();
};

Reg64::Reg64() { active = false; }

void Reg64::Init(RegAllocator16 *a, int r) {
    active = true;
    alloc = a;
    reg = r;
}

void Reg64::Destroy() { active = false; }
int Reg64::GetReg0() { return reg; }
int Reg64::GetReg1() { return reg + 1; }
int Reg64::GetReg2() { return reg + 2; }
int Reg64::GetReg3() { return reg + 3; }

class Connection {
public:
    uint64_t pad0;
    bool initialized; /* +0x08 */
    bool isServer;    /* +0x09 */

    void initialise(bool server);
    bool getIsServer();
};

void Connection::initialise(bool server) {
    initialized = true;
    isServer = server;
}

bool Connection::getIsServer() {
    return isServer;
}

class ConnectionUnix {
public:
    uint64_t pad0;
    int clientFd; /* +0x08 */
    int serverFd; /* +0x0c */

    bool isConnectedToClient();
    bool isConnectedToServer();
};

bool ConnectionUnix::isConnectedToClient() { return clientFd >= 0; }
bool ConnectionUnix::isConnectedToServer() { return serverFd >= 0; }

class ClientConnection {
public:
    uint64_t pad0;
    uint32_t pad8;
    uint32_t localEventPort; /* +0x0c */

    uint32_t getLocalEventPort();
};

uint32_t ClientConnection::getLocalEventPort() { return localEventPort; }

} /* namespace DebuggerSupport */
} /* namespace AGX */

namespace llvm {
namespace AGX3 {

struct uint4 {
    uint8_t v;
    uint4(uint8_t x);
};
uint4::uint4(uint8_t x) : v(x & 0xfU) {}

struct uint9 {
    uint16_t v;
    uint9(uint16_t x);
};
uint9::uint9(uint16_t x) : v(x & 0x1ffU) {}

struct uint17 {
    uint32_t v;
    uint17(uint32_t x);
};
uint17::uint17(uint32_t x) : v(x & 0x1ffffU) {}

struct uint48 {
    uint64_t v;
    uint48(uint64_t x);
};
uint48::uint48(uint64_t x) : v(x & 0xffffffffffffULL) {}

} /* namespace AGX3 */
} /* namespace llvm */

extern "C" {
struct VecU32 {
    uint32_t *beg;
    uint32_t *end;
    uint32_t *cap;
};

size_t agx_vec_u32_size(const VecU32 *v) { return (size_t)(v->end - v->beg); }
size_t agx_vec_u32_cap(const VecU32 *v) { return (size_t)(v->cap - v->beg); }

struct VecI32 {
    int *beg;
};

int *agx_vec_i32_idx(VecI32 *v, size_t n) { return &v->beg[n]; }

bool agx_is_overaligned_for_new(size_t align) { return align > 16; }

void agx_annotate_contiguous_container(const void *a, const void *b, const void *c, const void *d) {
    (void)a; (void)b; (void)c; (void)d;
}

uint32_t *agx_to_address_u32(uint32_t *p) { return p; }
void agx_alloc_destroy_u32(void *alloc, uint32_t *p) { (void)alloc; (void)p; }
}

struct DestroyVecWrap {
    void *v;
    DestroyVecWrap(void *p);
};
DestroyVecWrap::DestroyVecWrap(void *p) : v(p) {}

struct OptDestructBase {
    uint8_t dummy;
    uint8_t pad[0x17];
    bool engaged; /* +0x18 */
    OptDestructBase();
};
OptDestructBase::OptDestructBase() : dummy(0), engaged(false) {}
