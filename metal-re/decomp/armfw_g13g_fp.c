/* Instruction-matching pure-raw C decompilation of 26B131-arm64e
 * armfw_g13g-b100.macho (Apple Silicon M1 bare-metal GPU RTKit firmware:
 * all 17 leaf-PAC-protected FP32/FP64/FP16 hardware rounding routines
 * _ceilf/_ceil/_floorf/_floor/_roundf/_round/_truncf/_trunc/_rintf/_rint/
 * _nearbyintf/_nearbyint/___ceilf16/___floorf16/___roundf16/___truncf16/___rintf16).
 */

float fw_ceilf(float x) { return __builtin_ceilf(x); }
double fw_ceil(double x) { return __builtin_ceil(x); }
float fw_floorf(float x) { return __builtin_floorf(x); }
double fw_floor(double x) { return __builtin_floor(x); }
float fw_roundf(float x) { return __builtin_roundf(x); }
double fw_round(double x) { return __builtin_round(x); }
float fw_truncf(float x) { return __builtin_truncf(x); }
double fw_trunc(double x) { return __builtin_trunc(x); }
float fw_rintf(float x) { return __builtin_rintf(x); }
double fw_rint(double x) { return __builtin_rint(x); }
float fw_nearbyintf(float x) { return __builtin_nearbyintf(x); }
double fw_nearbyint(double x) { return __builtin_nearbyint(x); }
_Float16 fw_ceilf16(_Float16 x) { return __builtin_ceilf16(x); }
_Float16 fw_floorf16(_Float16 x) { return __builtin_floorf16(x); }
_Float16 fw_roundf16(_Float16 x) { return __builtin_roundf16(x); }
_Float16 fw_truncf16(_Float16 x) { return __builtin_truncf16(x); }
_Float16 fw_rintf16(_Float16 x) { return __builtin_rintf16(x); }
