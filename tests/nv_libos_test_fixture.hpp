// SPDX-License-Identifier: MIT
#ifndef NV_LIBOS_TEST_FIXTURE_HPP
#define NV_LIBOS_TEST_FIXTURE_HPP

#include <vector>
#include "NVGspLibosInit.hpp"

struct NVLibosTestLogs {
    std::vector<unsigned char> buffers[NV_GSP_LIBOS_610_LOG_COUNT];

    void bind(NVGspLibos610Backing &backing)
    {
        for (unsigned i = 0; i < NV_GSP_LIBOS_610_LOG_COUNT; ++i) {
            const auto bytes = NV_GSP_LIBOS_610_LOGS[i].bytes;
            buffers[i].assign(bytes, 0xa5);
            backing.logs[i] = {buffers[i].data(), 0x777000000ull + i * 0x10000ull, bytes};
        }
    }
};

#endif // NV_LIBOS_TEST_FIXTURE_HPP
