/* Matching decompilation of AGX::OccupancyManager<HAL400>::calculateOMUCost
 * (26B131 arm64e AGXMetalG18G @ 0x252d11f48, identical machine code across all 12 M3..M6 / A17..A20 Pro drivers).
 */

using uint8_t = unsigned char;
using uint32_t = unsigned int;

namespace std {
inline namespace __1 {
template <typename T>
struct optional {
    T value;
    bool has_value;
};
} // namespace __1
} // namespace std

namespace AGX {

struct PackedOMUInfo {
    uint32_t reserved : 1;
    uint32_t mode : 4;
    uint32_t unused_bits : 27;
    bool enabled;
    uint8_t pad[3];
    uint32_t fixedCost;
    uint32_t gprBudget;
    uint32_t auxBudget;
    uint32_t altBudget;
};

using OptionalU32 = std::optional<uint32_t>;

static inline uint32_t scaledOMUCost(float budget, uint32_t denom) {
    uint32_t cost = (uint32_t)__builtin_ceilf(1024.0f / (budget / (float)denom));
    uint32_t clamped = cost < 127u ? cost : 127u;
    return cost != 0u ? clamped : 1u;
}

namespace HAL400 {
struct Classes {};
struct Encoders {};
}

template <typename Classes, typename Encoders>
struct OccupancyManager {
    static uint32_t calculateOMUCost(
        const PackedOMUInfo &info,
        OptionalU32 threads,
        OptionalU32 gprs,
        OptionalU32 tgMem,
        OptionalU32 extraRes,
        OptionalU32 arg6,
        OptionalU32 arg7);
};

template <>
uint32_t OccupancyManager<HAL400::Classes, HAL400::Encoders>::calculateOMUCost(
    const PackedOMUInfo &info,
    OptionalU32 threads,
    OptionalU32 gprs,
    OptionalU32 tgMem,
    OptionalU32 extraRes,
    OptionalU32 arg6,
    OptionalU32 arg7)
{
    uint32_t result = 0;
    uint32_t mode = info.enabled ? (uint32_t)info.mode : 0u;
    uint32_t gprBudget = info.gprBudget;
    uint32_t auxBudget = info.auxBudget;
    uint32_t altBudget = info.altBudget;

    switch (mode) {
    case 1:
        result = info.fixedCost;
        break;
    case 2:
        if (gprs.has_value && (gprs.value & 0x3fffffffu))
            result = scaledOMUCost((float)gprBudget, gprs.value << 7);
        break;
    case 3: {
        uint32_t a = gprs.has_value ? (gprs.value << 2) : 0u;
        uint32_t b = extraRes.has_value ? extraRes.value : 0u;
        uint32_t total = a + b;
        if (total != 0u)
            result = scaledOMUCost((float)gprBudget, total << 5);
        break;
    }
    case 4:
        if (tgMem.has_value && tgMem.value != 0u)
            result = scaledOMUCost((float)altBudget, tgMem.value << 5);
        break;
    case 5: {
        uint32_t c1 = 0;
        if (gprs.has_value && (gprs.value & 0x3fffffffu))
            c1 = scaledOMUCost((float)gprBudget, gprs.value << 7);
        uint32_t c2 = 0;
        if (tgMem.has_value && tgMem.value != 0u)
            c2 = scaledOMUCost((float)altBudget, tgMem.value << 5);
        result = c1 > c2 ? c1 : c2;
        break;
    }
    case 6:
        if (arg6.has_value && arg6.value != 0u)
            result = scaledOMUCost((float)gprBudget, arg6.value << 5);
        break;
    case 7:
        if (arg6.has_value && arg6.value != 0u)
            result = scaledOMUCost((float)auxBudget, arg6.value << 5);
        break;
    case 8:
        if (arg7.has_value && arg7.value != 0u)
            result = scaledOMUCost((float)gprBudget, arg7.value << 5);
        break;
    case 9:
        if (arg7.has_value && arg7.value != 0u)
            result = scaledOMUCost((float)auxBudget, arg7.value << 5);
        break;
    default:
        return 0;
    }

    if (threads.has_value && threads.value != 0u) {
        uint32_t cap = 0x400u / ((threads.value + 31u) >> 5);
        if (cap < result)
            result = cap;
    }
    return result;
}

} // namespace AGX
