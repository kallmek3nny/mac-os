// SPDX-License-Identifier: MIT
#ifndef NV_GA107_NORMAL_BOOT_OWNER_HPP
#define NV_GA107_NORMAL_BOOT_OWNER_HPP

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

#endif // NV_GA107_NORMAL_BOOT_OWNER_HPP
