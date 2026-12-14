/*
 * NV3050Probe_info.c -- the kmod_info record. Without this file the bundle is
 * not a loadable kext at all.
 *
 * WHY THIS FILE EXISTS (2026-12-03)
 * ---------------------------------
 * Every native build up to and including artifacts/gt-build/
 * native-20261115T232051Z.tar.gz linked a Mach-O that contains NO `_kmod_info`
 * symbol, NO `__start`, NO `__stop`, NO `__realmain` and NO `__antimain`
 * (`llvm-nm` on Contents/MacOS/NV3050Probe prints none of them). That is the
 * measured cause of the failure recorded in intel-handoff66.md:
 *
 *     OpenCore 1.0.7: injection "Invalid Parameter", before any
 *     local-relocation line, for BOTH the full bundle and the relinked
 *     GT-only bundle.
 *
 * OpenCore's prelinked injector looks up `_kmod_info` in the executable's
 * symbol table before it links anything (OcAppleKernelLib,
 * PrelinkedInjectKext -> kmod address lookup) and returns EFI_INVALID_PARAMETER
 * when the symbol is absent. XNU's own loader has the same requirement: OSKext
 * refuses an executable without a kmod_info. So this was never an OpenCore
 * quirk, a relocation problem or an IOGraphicsFamily problem -- the binary had
 * no module record, on any loader.
 *
 * The earlier Makefile comment said "libkmod.a supplies the kmod_info
 * start/stop glue". That is half true and the false half is the bug:
 *
 *   - libkmod.a supplies `_start` and `_stop` (c_start.c / c_stop.c). They are
 *     tiny trampolines to `*_realmain` / `*_antimain`.
 *   - libkmod.a does NOT define `kmod_info`. c_start.c only DECLARES it
 *     (`extern kmod_info_t KMOD_INFO_NAME;`). The definition is the kext's own
 *     job. Xcode's kext template generates it as `<Product>_info.c`; a plain
 *     Makefile has to carry the file by hand. This is that file.
 *   - ld only pulls an archive member that resolves an undefined symbol.
 *     Nothing in the C++ objects references `_start`/`_stop`, so with no
 *     kmod_info record `-lkmod` linked exactly nothing and the link still
 *     succeeded. A link line that is satisfied by an archive contributing zero
 *     members is indistinguishable, by exit status, from a correct one.
 *
 * WHAT IT DEFINES
 * ---------------
 *   _kmod_info       the module record (KMOD_EXPLICIT_DECL). Must be an
 *                    EXTERNAL symbol: loaders find it by name.
 *   __realmain       optional C module-start hook, NULL for an IOKit kext
 *   __antimain       optional C module-stop hook, NULL for an IOKit kext
 *   __kext_apple_cc  compiler tag the kernel's C++ runtime glue expects
 *
 * C++ static constructors/destructors (every OSDefineMetaClassAndStructors in
 * this bundle) are run by the kernel itself from the __mod_init_func /
 * __mod_term_func sections when it starts the kext (OSRuntimeInitializeCPP),
 * not by `_start`. That is why `_realmain` is NULL and why -lkmod (rather than
 * -lkmodc++) is sufficient on every macOS this project targets.
 *
 * THE TWO STRINGS BELOW ARE LOAD BEARING
 * --------------------------------------
 * The name must equal CFBundleIdentifier and the version must equal
 * CFBundleVersion in Info.plist. KMOD_EXPLICIT_DECL stringifies its first
 * argument, so the identifier is written WITHOUT quotes; the version is an
 * ordinary string literal. tests/test_kext_kmod_glue.py parses this file and
 * Info.plist and fails if they diverge, and tools/check-kext-macho.py refuses
 * a built executable that lacks `_kmod_info`.
 *
 * KEXT_BUNDLE_ID / KEXT_BUNDLE_VERSION may be overridden with -D so that the
 * Intel-GT-only bundle (see Makefile, target gt-kext) reuses this one file
 * with its own identity rather than keeping a second copy that could drift.
 */

#include <mach/mach_types.h>

#ifndef KEXT_BUNDLE_ID
#define KEXT_BUNDLE_ID local.nv3050.NV3050Probe
#endif

#ifndef KEXT_BUNDLE_VERSION
#define KEXT_BUNDLE_VERSION "0.1.0"
#endif

extern kern_return_t _start(kmod_info_t *ki, void *data);
extern kern_return_t _stop(kmod_info_t *ki, void *data);

/*
 * KMOD_EXPLICIT_DECL applies `#name` directly, which would stringify the
 * macro NAME ("KEXT_BUNDLE_ID") instead of its value. One level of
 * indirection forces the argument to be expanded first.
 */
#define NV_KMOD_DECL(id, version, start, stop) \
	KMOD_EXPLICIT_DECL(id, version, start, stop)

__attribute__((visibility("default")))
NV_KMOD_DECL(KEXT_BUNDLE_ID, KEXT_BUNDLE_VERSION, _start, _stop)

__private_extern__ kmod_start_func_t *_realmain = 0;
__private_extern__ kmod_stop_func_t  *_antimain = 0;
__private_extern__ int _kext_apple_cc = __APPLE_CC__;
