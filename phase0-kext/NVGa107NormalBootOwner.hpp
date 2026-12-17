// SPDX-License-Identifier: MIT
#ifndef NV_GA107_NORMAL_BOOT_OWNER_HPP
#define NV_GA107_NORMAL_BOOT_OWNER_HPP

#include "NVGa107BootInputs.hpp"
#include "NVGspBootPrefixOwnerResult.hpp"

// Invoke once with the prefix from nvGa107BuildNormalBootPrefixInput() and
// the owner's existing write decision in io->allowWrites. The coordinator
// supplies the first planned FWSEC write on an admitted dry run. Capturing
// the return code with this invocation's output also preserves preflight
// refusals and any resource obligations from a partially executed prefix.
static inline NVGspBootPrefixOwnerResult nvGa107RunNormalBootOwner(
    const NVGspBootPrefixInput *prefix, const NVGspBootIo *io,
    const NVGspRunTiming *timing, const NVGspBootPrefixBudget *budget)
{
    NVGspBootPrefixResult report = {};
    const NVGspBootPrefixStatus status =
        nvGspRunNormalBootPrefix(prefix, io, timing, budget, &report);
    return nvGspCaptureBootPrefixResult(status, report);
}

struct NVGa107NormalBootAttemptInput {
    const NVGa107BootFacts *facts;
    const NVGa107FwsecFuse *fuse;
    const NVVbiosAcquireOutcome *capture;
    const NVGa107NormalBootMapping *mapping;
    const NVGa107NormalBootPrefixSources *sources;
    const NVGspQueuePlan *queue;
    const NVGspLibos610Backing *libos;
};

enum NVGa107NormalBootAttemptStage {
    NV_GA107_NORMAL_BOOT_ATTEMPT_ADMISSION,
    NV_GA107_NORMAL_BOOT_ATTEMPT_COMPOSITION,
    NV_GA107_NORMAL_BOOT_ATTEMPT_RUNNER,
    NV_GA107_NORMAL_BOOT_ATTEMPT_LIBOS
};

struct NVGa107NormalBootAttemptResult {
    NVGa107NormalBootAttemptStage stage;
    NVGa107BootInputsVerdict admission;
    NVGa107NormalBootPrefixVerdict composition; // meaningful after admission
    NVGspBootPrefixOwnerResult owner; // meaningful at RUNNER stage
};

static inline bool nvGa107LibosDmaDisjoint(const NVGspLibos610Backing &libos,
                                          const NVGa107NormalBootMapping &mapping,
                                          const NVGa107NormalBootPrefixSources &sources)
{
    const auto &wpr = sources.wprMetadata;
    const NVGspBootPrefixSpan list = {libos.listAddress, libos.listBytes};
    const NVGspBootPrefixSpan rmArgs = {libos.rmArgsAddress, NV_GSP_CACHED_ARGS_PAGE_BYTES};
    if (!nvGspBootPrefixSpanValid(list) || nvGspBootPrefixSpansOverlap(list, rmArgs)) return false;
    const NVGspBootPrefixSpan others[] = {{mapping.fwsecDmaAddress, mapping.fwsecDmaBytes},
        {mapping.booterDmaAddress, mapping.booterDmaBytes}, {mapping.wprMetaDmaAddress, mapping.wprMetaDmaBytes},
        {sources.bootloader.iova, sources.bootloader.mappedBytes}, {wpr.sysmemAddrOfRadix3Elf, NV_GSP_WPR_SYSMEM_PAGE_BYTES},
        {wpr.sysmemAddrOfSignature, wpr.sizeOfSignature}, {wpr.sysmemAddrOfCrashReportQueue, wpr.sizeOfCrashReportQueue}};
    for (const auto &span : others)
        if (span.bytes && nvGspBootPrefixSpansOverlap(span, rmArgs)) return false;
    for (const auto &log : libos.logs) {
        const NVGspBootPrefixSpan logSpan = {log.address, log.bytes};
        for (const auto &span : others)
            if (span.bytes && nvGspBootPrefixSpansOverlap(span, logSpan)) return false;
    }
    for (NVU32 i = 0; i < libos.queuePageCount; ++i) {
        const NVGspBootPrefixSpan page = {libos.queuePages[i], NV_GSP_QUEUE_PAGE_BYTES};
        if (nvGspBootPrefixSpansOverlap(list, page)) return false;
        for (const auto &span : others)
            if (span.bytes && nvGspBootPrefixSpansOverlap(span, page)) return false;
    }
    return true;
}

// Join and run one attempt while the owner's backing remains held. The owner
// supplies exclusive prefix workspace and keeps any outstanding obligations
// from earlier attempts. Each builder's return gates the next call even if
// the workspace still contains a valid prefix from a previous attempt.
static inline NVGa107NormalBootAttemptResult nvGa107AttemptNormalBoot(
    const NVGa107NormalBootAttemptInput &input, const NVGspBootIo *io,
    const NVGspRunTiming *timing, const NVGspBootPrefixBudget *budget,
    NVGspBootPrefixInput *workspace)
{
    NVGa107NormalBootInputs admitted = {};
    NVGa107NormalBootAttemptResult result = {};
    result.stage = NV_GA107_NORMAL_BOOT_ATTEMPT_ADMISSION;
    result.admission = nvGa107BuildNormalBootInputs(input.facts, input.fuse, input.capture,
        input.sources ? &input.sources->wprMetadata : nullptr, input.mapping, &admitted);
    if (result.admission != NV_GA107_BOOT_INPUTS_OK) return result;

    result.stage = NV_GA107_NORMAL_BOOT_ATTEMPT_LIBOS;
    if (!input.libos || !input.queue || !nvGspQueuePlan610Valid(*input.queue) ||
        input.libos->listAddress != input.sources->libosListDmaAddress ||
        input.libos->listBytes != input.sources->libosListMappingBytes ||
        !nvGspLibos610BackingMatches(*input.queue, *input.libos) ||
        !nvGa107LibosDmaDisjoint(*input.libos, *input.mapping, *input.sources))
        return result;

    const auto &libos = *input.libos;
    result.stage = NV_GA107_NORMAL_BOOT_ATTEMPT_COMPOSITION;
    for (const auto &log : libos.logs) {
        if (workspace && nvFwsecFrtsAliases(workspace, sizeof(*workspace), log.cpu, log.bytes)) {
            result.composition = NV_GA107_NORMAL_BOOT_PREFIX_ERR_ALIAS;
            return result;
        }
    }
    if (workspace &&
        (nvFwsecFrtsAliases(workspace, sizeof(*workspace), &input, sizeof(input)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), input.facts, sizeof(*input.facts)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), input.fuse, sizeof(*input.fuse)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), input.capture, sizeof(*input.capture)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), input.mapping, sizeof(*input.mapping)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), io, sizeof(*io)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), timing, sizeof(*timing)) ||
          nvFwsecFrtsAliases(workspace, sizeof(*workspace), budget, sizeof(*budget)) ||
          nvFwsecFrtsAliases(workspace, sizeof(*workspace), input.queue, sizeof(*input.queue)) ||
          nvFwsecFrtsAliases(workspace, sizeof(*workspace), &libos, sizeof(libos)) ||
          nvFwsecFrtsAliases(workspace, sizeof(*workspace), libos.list, libos.listBytes) ||
          nvFwsecFrtsAliases(workspace, sizeof(*workspace), libos.rmArgs, libos.rmArgsBytes) ||
          nvFwsecFrtsAliases(workspace, sizeof(*workspace), libos.shared, libos.sharedBytes) ||
          nvFwsecFrtsAliases(workspace, sizeof(*workspace), libos.queuePages,
                              (NVGspWprU64)libos.queuePageCount * sizeof(*libos.queuePages)))) {
        result.composition = NV_GA107_NORMAL_BOOT_PREFIX_ERR_ALIAS;
        return result;
    }
    result.composition = nvGa107BuildNormalBootPrefixInput(&admitted, input.sources, workspace);
    if (result.composition != NV_GA107_NORMAL_BOOT_PREFIX_OK) return result;

    result.stage = NV_GA107_NORMAL_BOOT_ATTEMPT_RUNNER;
    result.owner = nvGa107RunNormalBootOwner(workspace, io, timing, budget);
    return result;
}

#endif // NV_GA107_NORMAL_BOOT_OWNER_HPP
