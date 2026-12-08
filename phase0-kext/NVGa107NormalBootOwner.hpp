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
};

enum NVGa107NormalBootAttemptStage {
    NV_GA107_NORMAL_BOOT_ATTEMPT_ADMISSION,
    NV_GA107_NORMAL_BOOT_ATTEMPT_COMPOSITION,
    NV_GA107_NORMAL_BOOT_ATTEMPT_RUNNER
};

struct NVGa107NormalBootAttemptResult {
    NVGa107NormalBootAttemptStage stage;
    NVGa107BootInputsVerdict admission;
    NVGa107NormalBootPrefixVerdict composition; // meaningful after admission
    NVGspBootPrefixOwnerResult owner; // meaningful at RUNNER stage
};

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

    result.stage = NV_GA107_NORMAL_BOOT_ATTEMPT_COMPOSITION;
    if (workspace &&
        (nvFwsecFrtsAliases(workspace, sizeof(*workspace), &input, sizeof(input)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), input.facts, sizeof(*input.facts)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), input.fuse, sizeof(*input.fuse)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), input.capture, sizeof(*input.capture)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), input.mapping, sizeof(*input.mapping)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), io, sizeof(*io)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), timing, sizeof(*timing)) ||
         nvFwsecFrtsAliases(workspace, sizeof(*workspace), budget, sizeof(*budget)))) {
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
