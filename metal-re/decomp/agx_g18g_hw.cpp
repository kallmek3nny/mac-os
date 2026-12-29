/* Instruction-matching decompilation of 26B131-arm64e AGXMetalG18G (Apple Silicon M6 / HAL400)
 * hardware DataBufferAllocator and Texture mip-level routines.
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;
using uint64_t = unsigned long long;
using size_t = unsigned long;

enum AGXTextureMemoryLayout {
    AGXTextureMemoryLayout4 = 4
};

namespace AGX {

namespace HAL400 {
struct Encoders {};
struct Classes {};
}

template <size_t N>
class DataBufferAllocator {
public:
    uint8_t pad[0x758];
    uint32_t dbMode;
    uint8_t remapEnabled;

    uint32_t remapDBClass(uint32_t dbClass, bool flag) const;
};

template <>
uint32_t DataBufferAllocator<45>::remapDBClass(uint32_t dbClass, bool) const {
    if (remapEnabled != 1)
        return dbClass;
    switch (dbMode) {
    case 1:
        if (dbClass == 10) return 36;
        if (dbClass == 11) return 37;
        return dbClass;
    case 3:
        if (dbClass == 10) return 39;
        if (dbClass == 11) return 40;
        return dbClass;
    case 7:
        if (dbClass == 10) return 42;
        if (dbClass == 11) return 43;
        return dbClass;
    default:
        return dbClass;
    }
}

template <AGXTextureMemoryLayout Layout, typename Encoders, typename Classes>
class Texture {
public:
    enum View { View0 = 0 };
    uint8_t pad0[0x80];
    uint32_t width;
    uint32_t height;
    uint8_t pad1[0xd8 - 0x88];
    uint32_t blockW;
    uint32_t blockH;
    uint8_t pad2[0x194 - 0xe0];
    uint8_t storageLayout;

    size_t sumLevelSizesTiled(uint32_t bw, uint32_t bh, uint32_t level, uint32_t slice, uint32_t extra) const;
    size_t sumLevelSizesTwiddled(uint32_t bw, uint32_t bh, uint32_t level, uint32_t zero, uint32_t extra) const;

    template <View V>
    size_t getLevelOffset(uint32_t slice, uint32_t level) const;
};

template <>
template <>
size_t Texture<AGXTextureMemoryLayout4, HAL400::Encoders, HAL400::Classes>::getLevelOffset<Texture<AGXTextureMemoryLayout4, HAL400::Encoders, HAL400::Classes>::View0>(uint32_t slice, uint32_t level) const {
    uint32_t w = width > 1u ? width : 1u;
    uint32_t bw = (w + blockW - 1u) / blockW;
    uint32_t h = height > 1u ? height : 1u;
    uint32_t bh = (h + blockH - 1u) / blockH;
    if ((uint64_t)storageLayout == 2ULL)
        return sumLevelSizesTiled(bw, bh, level, slice, slice);
    return sumLevelSizesTwiddled(bw, bh, level, 0, slice);
}

} // namespace AGX
