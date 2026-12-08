// SPDX-License-Identifier: MIT
#ifndef NV_GSP_BOOT_PREFIX_OWNER_RESULT_HPP
#define NV_GSP_BOOT_PREFIX_OWNER_RESULT_HPP

#include "NVGspBootPrefixRunner.hpp"

enum NVGspBootPrefixReportKind {
    NV_GSP_PREFIX_OWNER_STATUS_ONLY,
    NV_GSP_PREFIX_OWNER_READ_ONLY,
    NV_GSP_PREFIX_OWNER_EXECUTION
};

// One invocation. The owner keeps any outstanding resource obligations from
// earlier invocations separately. Only READ_ONLY supplies a planned write.
struct NVGspBootPrefixOwnerResult {
    NVGspBootPrefixStatus returnedStatus;
    NVGspBootPrefixReportKind kind;
    NVGspBootPrefixResult report; // meaningful for READ_ONLY and EXECUTION
};

// Pass the return value and output buffer from the same prefix call. Early
// refusals leave that buffer untouched, so check the return before reading it.
// No I/O, time source, or write-enable decision is needed to capture the result.
static inline NVGspBootPrefixOwnerResult nvGspCaptureBootPrefixResult(
    NVGspBootPrefixStatus returnedStatus, const NVGspBootPrefixResult &output)
{
    NVGspBootPrefixReportKind kind = NV_GSP_PREFIX_OWNER_STATUS_ONLY;
    switch (returnedStatus) {
    case NV_GSP_PREFIX_DISABLED:
        kind = NV_GSP_PREFIX_OWNER_READ_ONLY;
        break;
    case NV_GSP_PREFIX_OBSERVED_SEC2_COMPLETION:
    case NV_GSP_PREFIX_ERR_CLOCK:
    case NV_GSP_PREFIX_ERR_FWSEC:
    case NV_GSP_PREFIX_ERR_GSP:
    case NV_GSP_PREFIX_ERR_SEC2:
        kind = NV_GSP_PREFIX_OWNER_EXECUTION;
        break;
    case NV_GSP_PREFIX_NOT_ATTEMPTED:
    case NV_GSP_PREFIX_ACTIVE:
    case NV_GSP_PREFIX_ERR_INPUT:
    case NV_GSP_PREFIX_ERR_FWSEC_PLAN:
    case NV_GSP_PREFIX_ERR_GSP_PLAN:
    case NV_GSP_PREFIX_ERR_SEC2_PLAN:
    case NV_GSP_PREFIX_ERR_METADATA:
    case NV_GSP_PREFIX_ERR_BINDING:
    case NV_GSP_PREFIX_ERR_MAPPING:
    case NV_GSP_PREFIX_ERR_BUDGET:
    case NV_GSP_PREFIX_ERR_IO:
    case NV_GSP_PREFIX_ERR_ALIAS:
    case NV_GSP_PREFIX_ERR_WPR2_READ:
    case NV_GSP_PREFIX_ERR_WPR2_UP:
        break;
    }
    if (kind == NV_GSP_PREFIX_OWNER_STATUS_ONLY || output.status != returnedStatus)
        return {returnedStatus, NV_GSP_PREFIX_OWNER_STATUS_ONLY, {}};

    // Keep the entire published result, including child faults, partial
    // mailbox publication, clock evidence, and every retention/quarantine flag.
    return {returnedStatus, kind, output};
}

#endif // NV_GSP_BOOT_PREFIX_OWNER_RESULT_HPP
