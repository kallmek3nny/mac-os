// SPDX-License-Identifier: MIT
#ifndef NV_BOOTLOADER_TEST_FIXTURE_HPP
#define NV_BOOTLOADER_TEST_FIXTURE_HPP

#include <fstream>
#include <iterator>
#include <vector>
#include "NVGspBootPrefixRunner.hpp"

struct NVBootloaderTestFixture {
    std::vector<unsigned char> container, mapped;
    NVGspWprBootUcodePlan plan = {};

    bool load(const char *path)
    {
        std::ifstream file(path, std::ios::binary);
        container.assign(std::istreambuf_iterator<char>(file), {});
        if (nvGspPlanWprBootUcode(container.data(), static_cast<NVU32>(container.size()),
                                &plan) != NV_GSP_WPR_BOOT_OK) return false;
        mapped.assign(container.begin() + plan.sourceOffset,
                      container.begin() + plan.sourceOffset + plan.sourceBytes);
        mapped.resize(plan.allocationBytes, 0);
        return true;
    }

    NVGspWprBootloaderBacking bind(NVGspWprImageInput &image, NVGspWprU64 iova) const
    {
        image.bootloaderGpuAddress = iova;
        image.bootloaderBytes = plan.sourceBytes;
        image.bootloaderCodeOffset = plan.monitorCodeOffset;
        image.bootloaderDataOffset = plan.monitorDataOffset;
        image.bootloaderManifestOffset = plan.manifestOffset;
        return {container.data(), static_cast<NVU32>(container.size()), mapped.data(),
                static_cast<NVU32>(mapped.size()), iova};
    }
};

#endif // NV_BOOTLOADER_TEST_FIXTURE_HPP
