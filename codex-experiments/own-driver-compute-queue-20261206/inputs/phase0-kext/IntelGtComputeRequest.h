// SPDX-License-Identifier: MIT
#ifndef IntelGtComputeRequest_h
#define IntelGtComputeRequest_h

#include "IntelGtBlitABI.h"

static inline unsigned int igGtComputeJobCount(unsigned int lanes)
{
    if (!lanes || lanes > IGGT_COMPUTE_MAX_LANES) return 0;
    return (lanes + IGGT_COMPUTE_LANES - 1) / IGGT_COMPUTE_LANES;
}

static inline unsigned int igGtComputeValidateLanes(
    const struct IgGtComputeLanesRequest *request)
{
    if (!request || request->reserved) return 0;
    const unsigned int jobs = igGtComputeJobCount(request->laneCount);
    if (!jobs) return 0;
    for (unsigned int job = 0; job < IGGT_COMPUTE_JOBS; ++job) {
        for (unsigned int lane = 0; lane < IGGT_COMPUTE_LANES; ++lane) {
            const unsigned int index = job * IGGT_COMPUTE_LANES + lane;
            const int value = request->data.inputs[job][lane];
            if (index >= request->laneCount && value != 0) return 0;
            if (value < -IGGT_COMPUTE_MAX_INPUT || value > IGGT_COMPUTE_MAX_INPUT) return 0;
        }
    }
    return jobs;
}

#endif // IntelGtComputeRequest_h
