#
# NV3050Probe -- Phase 0/2/3 kext
#
# Plain make rather than an Xcode project so the build is legible and you can
# see exactly which flags a kext needs. Xcode's kext template does the same
# thing behind a GUI.
#

KEXT_NAME    := NV3050Probe
BUNDLE_ID    := local.nv3050.$(KEXT_NAME)
KEXT_BUNDLE  := $(KEXT_NAME).kext
BUILD_DIR    := build
CONTENTS     := $(BUILD_DIR)/$(KEXT_BUNDLE)/Contents
MACOS_DIR    := $(CONTENTS)/MacOS
INSTALL_DIR  := /Library/Extensions

#
# The existing probes remain read-only. IntelGtBringup is a separate,
# explicitly opt-in Tiger Lake hardware writer (iggt-bringup=1/2/3).
# No boot argument means it declines start before touching PCI/MMIO.
# iggt-surface-install=1 is an additional gate under that SAME Bringup owner;
# it maps noncontiguous sysmem through the Tiger Lake IOMapper and installs only
# private-PPGTT arena leaves 64..511 with exact snapshot/readback/rollback.
# IntelGtSurfaceStageService is independently gated by iggt-surface-stage=1.
# It allocates noncontiguous owned sysmem, maps it through the exact Tiger Lake
# device IOMapper, flattens the Intel-domain segments into 4 KiB pages, and
# stops before any BAR mapping, PPGTT mutation, command submission or user ABI.
# IntelSinkCandidateService is also staged: igsink-candidate=1 permits the
# backing allocation, igsink-ggtt-map=1 additionally permits reversible Intel
# GGTT PTE writes, and igsink-peer-map=1 additionally permits mapping that SAME
# backing through the RTX 3050 provider's device-specific IOMapper. The
# NVPeerMapperProbe itself remains read-only and only proves the mapper exists.
# NVGspQueueObserver is independently gated by nvgsp-queue-observe=1 and only
# reads the four PGSP RM queue pointer registers; it never changes PCI command
# state, shared queue memory or GPU MMIO.
# NVGspWprFactsObserver is independently gated by nvgsp-wpr-facts-observe=1 and
# only reads the GA107 usable-FB, display-fuse and VGA-workspace registers. It
# never opens the PCI device, changes command state, or writes GPU/MMIO state.
# NVGspQueueBackingService is independently gated by nvgsp-queue-memory=1. It
# allocates and DMA-maps brand-new sysmem, then writes only that owned memory to
# rehearse NVIDIA's page table + command-queue header. It does not install GSP
# cached args, publish PGSP HEAD/TAIL, or issue any GPU/MMIO write.
# NVGspBootArgsRehearsalService is independently gated by
# nvgsp-bootargs-memory=1. It allocates only private RMARGS/LibOS-list pages,
# maps them through the GA107 device mapper, composes the source-backed boot
# argument images and publishes the would-be mailbox values. It contains no
# BAR0 mapping and no mailbox/MMIO write path.
# NVGspRmImageStageService is independently gated by nvgsp-rm-image-stage=1.
# It consumes only the distinct NVGspRmFirmware property, allocates private
# noncontiguous sysmem, builds the source-backed Radix3 image and publishes its
# GA107-domain root address. It contains no WPR, Booter, BAR0 or MMIO write path.
# NVGspWprBootUcodeStageService is independently gated by
# nvgsp-wpr-boot-ucode-stage=1. It consumes the existing NVGspFirmware nvfw
# container, stages the complete WPR boot-ucode payload in private cached sysmem
# and requires one contiguous GA107-domain IOVA. It does not write WPR, execute
# Booter, map BAR0, or issue any GPU/MMIO write.
# NVGspWprMetaStageService is independently gated by nvgsp-wpr-meta-stage=1.
# It snapshots the already-validated Radix3, boot-ucode and runtime-fact stages,
# composes the exact 256-byte cold-boot metadata into a fresh GA107-mapped
# sysmem page, and stops before WPR, Booter, mailbox or any device write.
# None of these gates submit NVIDIA GPU work or program the display plane.
# This is an experimental BCS0 execution backend, not a Metal driver.
#
SOURCES      := NV3050Probe.cpp NVPeerMapperProbe.cpp NVGspQueueObserver.cpp \
	NVGspWprFactsObserver.cpp NVGspQueueBackingService.cpp NVGspBootArgsRehearsalService.cpp \
	NVGspRmImageStageService.cpp NVGspWprBootUcodeStageService.cpp NVGspWprMetaStageService.cpp \
	NVVbiosCaptureService.cpp \
	IntelDisplayProbe.cpp IntelFbPresentProbe.cpp IntelSinkCandidateService.cpp \
	IntelGtProbe.cpp IntelGtBringup.cpp IntelGtBringupSurface.cpp IntelGtPersistentSurfaces.cpp IntelGtSurfaceStageService.cpp IntelGtFill.cpp IntelGtBlitUserClient.cpp IntelGtScanout.cpp IntelGtPresent.cpp
OBJECTS      := $(SOURCES:%.cpp=$(BUILD_DIR)/%.o)

#
# The kmod_info record. NOT optional and NOT supplied by any library: see the
# header of NV3050Probe_info.c. Every bundle built before 2026-12-03 linked
# without it, which is why OpenCore answered "Invalid Parameter" and why no
# loader could ever have started this kext. It is a C file because Apple's own
# kext template generates it as C, and because KMOD_EXPLICIT_DECL is a C
# aggregate initialiser.
#
C_SOURCES    := NV3050Probe_info.c
C_OBJECTS    := $(C_SOURCES:%.c=$(BUILD_DIR)/%.o)

#
# make gt-kext -- the Intel-GT-only bundle, build/IntelGtAccel.kext.
#
# OpenCore can only inject a kext whose OSBundleLibraries all live in the BOOT
# kernel collection. com.apple.iokit.IOGraphicsFamily does not (measured on the
# laptop, intel-handoff66.md), and exactly one translation unit in this tree
# needs it: IntelFbPresentProbe.cpp, the IOFramebuffer subclass. The files
# below are a CLOSED set -- they reference each other and nothing else in
# SOURCES (measured with llvm-nm over a cross-compile of every object,
# 2026-12-03) -- so they link into a bundle that depends on IOPCIFamily and the
# KPIs only, which OpenCore can inject.
#
# The two bundles define the same IOKit classes (IntelGtBringup,
# IntelGtBlitUserClient). NEVER enable both in one boot: the second to load is
# refused for duplicate OSMetaClass names.
#
# tests/test_kext_gt_bundle.py pins: every GT_SOURCES entry is also in SOURCES,
# no GT source includes an IOGraphicsFamily header, and IntelGtAccel-Info.plist
# names neither IOGraphicsFamily nor any IOClass the six files do not register.
#
GT_KEXT_NAME   := IntelGtAccel
GT_BUNDLE_ID   := local.nv3050.$(GT_KEXT_NAME)
GT_VERSION     := 0.1.0
GT_KEXT_BUNDLE := $(GT_KEXT_NAME).kext
GT_BUILD_DIR   := $(BUILD_DIR)/gt
GT_CONTENTS    := $(BUILD_DIR)/$(GT_KEXT_BUNDLE)/Contents
GT_MACOS_DIR   := $(GT_CONTENTS)/MacOS
GT_SOURCES     := IntelGtBringup.cpp IntelGtBringupSurface.cpp IntelGtPersistentSurfaces.cpp \
	IntelGtFill.cpp IntelGtBlitUserClient.cpp IntelGtScanout.cpp IntelGtPresent.cpp
GT_OBJECTS     := $(GT_SOURCES:%.cpp=$(BUILD_DIR)/%.o)
GT_INFO_OBJECT := $(GT_BUILD_DIR)/$(GT_KEXT_NAME)_info.o

# Capture the RTX 3050 VBIOS independently of the combined driver. This
# bundle has no framebuffer dependency and does not include NV3050Probe,
# which changes PCI command state even with GSP MMIO writes disabled.
NV_VBIOS_KEXT_NAME   := NVVbiosCapture
NV_VBIOS_BUNDLE_ID   := local.nv3050.$(NV_VBIOS_KEXT_NAME)
NV_VBIOS_VERSION     := 0.1.3
NV_VBIOS_CONTENTS    := $(BUILD_DIR)/$(NV_VBIOS_KEXT_NAME).kext/Contents
NV_VBIOS_EXECUTABLE  := $(NV_VBIOS_CONTENTS)/MacOS/$(NV_VBIOS_KEXT_NAME)
NV_VBIOS_OBJECTS     := $(BUILD_DIR)/NVVbiosCaptureService.o
NV_VBIOS_INFO_OBJECT := $(BUILD_DIR)/nv-vbios/$(NV_VBIOS_KEXT_NAME)_info.o

SDK          := $(shell xcrun --sdk macosx --show-sdk-path)
CXX          := $(shell xcrun --sdk macosx --find clang++)
CC           := $(shell xcrun --sdk macosx --find clang)
NM           := $(shell xcrun --sdk macosx --find nm)
ARCH         := -arch x86_64

#
# Kernel code has no libc, no C++ runtime, no exceptions, no RTTI, and no
# stack protector. -mkernel and -fapple-kext enforce that. Omitting any of
# these produces a kext that links but fails to load with undefined symbols.
#
KERNEL_FLAGS := \
	-mkernel \
	-fapple-kext \
	-fno-builtin \
	-fno-common \
	-fno-exceptions \
	-fno-rtti \
	-fno-stack-protector \
	-nostdinc \
	-nostdinc++ \
	-DKERNEL \
	-DKERNEL_PRIVATE \
	-DDRIVER_PRIVATE \
	-DAPPLE \
	-DNeXT

INCLUDES     := \
	-I$(SDK)/System/Library/Frameworks/Kernel.framework/Headers \
	-I$(SDK)/System/Library/Frameworks/Kernel.framework/PrivateHeaders

CXXFLAGS     := $(ARCH) $(KERNEL_FLAGS) $(INCLUDES) -isysroot $(SDK) \
	-std=c++17 -O2 -Wall -Wextra -Wno-unused-parameter -MMD -MP

#
# The C dialect for NV3050Probe_info.c. Deliberately NOT $(KERNEL_FLAGS):
# -fapple-kext, -fno-rtti, -fno-exceptions and -nostdinc++ are C++ driver flags,
# and a warning promoted by a future -Werror on a file this small would burn a
# build attempt on the one translation unit that cannot be wrong in an
# interesting way. The flags that matter to C are repeated here.
#
KERNEL_CFLAGS := \
	-mkernel \
	-fno-builtin \
	-fno-common \
	-fno-stack-protector \
	-nostdinc \
	-DKERNEL \
	-DKERNEL_PRIVATE \
	-DDRIVER_PRIVATE \
	-DAPPLE \
	-DNeXT

CFLAGS       := $(ARCH) $(KERNEL_CFLAGS) $(INCLUDES) -isysroot $(SDK) \
	-O2 -Wall -Wextra -MMD -MP

#
# -Xlinker passes exactly ONE token to ld. That matters here, because ld64
# splits its flags into two classes and they look identical on this line:
#
#   -kext              takes NO argument
#   -object_path_lto   takes a PATH, read from ld's next argv entry
#
# `-Xlinker -object_path_lto` used to sit between `-kext` and `-lkmod`. ld saw
# `-object_path_lto -lkmod` and took `-lkmod` as the LTO object path, so
# libkmod.a was never linked -- and libkmod.a is what supplies the start/stop
# glue that makes a bundle loadable at all. Nothing on the host can
# see that: it is a linker-argument bug, and this project has never run a
# linker. The flag was also dead weight, since no -flto appears in CXXFLAGS.
#
# CORRECTION, 2026-12-03. The sentence above used to say libkmod.a supplies
# "the kmod_info start/stop glue". It supplies _start and _stop ONLY. The
# kmod_info record is the kext's own (NV3050Probe_info.c), and until that file
# existed nothing referenced _start/_stop, so ld pulled ZERO members out of
# libkmod.a and still exited 0. `-lkmod` on the link line is necessary and was
# never sufficient. The link rule below now PROVES the record is present with
# nm rather than trusting the exit status a second time.
#
# Passing it properly would need TWO -Xlinker tokens:
#   -Xlinker -object_path_lto -Xlinker /path/to/lto.o
# `tests/test_kext_makefile.py` asserts that rule for every argument-taking
# ld64 flag, so re-adding one bare cannot pass silently again.
#
LDFLAGS      := $(ARCH) -isysroot $(SDK) \
	-nostdlib \
	-Xlinker -kext \
	-lkmod \
	-lcc_kext

#
# NOT added blind: -lkmodc++. Xcode's kext product type links it for C++ kexts,
# and it is the usual supplier of the static-constructor glue that
# OSDefineMetaClassAndStructors relies on. It is left out here because adding a
# library that turns out not to exist in the guest's SDK fails the link with
# "library not found", which would burn the operator's one attempt on a fault
# this file introduced. If STEP 7 reports undefined C++ runtime symbols at link
# time, add -lkmodc++ above -lcc_kext and re-run; see
# OPERATOR-ACTION-step7-build.md.
#

# make PANIC_TEST=1 -- Phase 0 KDP milestone build. Faults on purpose.
ifdef PANIC_TEST
CXXFLAGS += -DPANIC_TEST
endif

#
# make PHASE4_ALLOW_WRITES=1 -- enables NVIDIA hardware writes.
# IntelGtBringup writes are separately gated by the iggt-bringup boot argument. Without it NV3050Probe::regWrite32() refuses every store and the
# Phase 4 state machine stops at ERR_WRITES_DISABLED, reporting which write it
# would have issued.
#
# This is a separate flag rather than a runtime boot-arg on purpose: a runtime
# switch means a stock binary is one nvram command away from writing to the
# card, whereas this way the read-only property is a fact about the binary.
#
ifdef PHASE4_ALLOW_WRITES
CXXFLAGS += -DPHASE4_ALLOW_WRITES
endif

.PHONY: all clean install uninstall load unload reload log ioreg check

all: $(BUILD_DIR)/$(KEXT_BUNDLE)

$(BUILD_DIR)/$(KEXT_BUNDLE): $(MACOS_DIR)/$(KEXT_NAME) $(CONTENTS)/Info.plist
	@echo "built $@"
ifdef PANIC_TEST
	@echo "*** PANIC_TEST build -- this kext faults deliberately in start() ***"
endif
ifdef PHASE4_ALLOW_WRITES
	@echo "*** PHASE4_ALLOW_WRITES build -- this kext CAN WRITE to the GPU ***"
	@echo "*** Intel GT hardware writes require iggt-bringup separately. ***"
endif

#
# check-loadable: the three symbols a loader needs, read back out of the linked
# executable. A link that exits 0 is not evidence (see LDFLAGS above); this is.
#   _kmod_info  EXTERNAL definition -- OpenCore and XNU both find it by name
#   __start     definition, pulled from libkmod.a by the kmod_info record
#   __stop      likewise
# $(1) is the executable. Fails the build, and removes the unusable output so
# a later `make` cannot mistake it for a product.
#
define check-loadable
	@$(NM) -g $(1) | grep -q ' [DS] _kmod_info$$' || { \
		echo "*** $(1): no external _kmod_info -- NOT a loadable kext ***"; \
		rm -f $(1); exit 1; }
	@$(NM) $(1) | grep -q ' [Tt] __start$$' || { \
		echo "*** $(1): no __start -- libkmod.a contributed nothing ***"; \
		rm -f $(1); exit 1; }
	@$(NM) $(1) | grep -q ' [Tt] __stop$$' || { \
		echo "*** $(1): no __stop -- libkmod.a contributed nothing ***"; \
		rm -f $(1); exit 1; }
	@echo "loadable: $(1) carries _kmod_info, __start, __stop"
endef

$(MACOS_DIR)/$(KEXT_NAME): $(OBJECTS) $(C_OBJECTS)
	@mkdir -p $(MACOS_DIR)
	$(CXX) $(LDFLAGS) -o $@ $(OBJECTS) $(C_OBJECTS)
	$(call check-loadable,$@)

$(CONTENTS)/Info.plist: Info.plist Makefile
	@mkdir -p $(CONTENTS)
	# IOCFUnserialize rejects CRLF XML even when plutil -lint accepts it.
	# Serialize the built dictionary as canonical XML, independent of checkout EOLs.
	plutil -convert xml1 -o $@ $<
	@plutil -lint $@

$(BUILD_DIR)/%.o: %.cpp
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

-include $(OBJECTS:.o=.d)
-include $(C_OBJECTS:.o=.d)

#
# The GT-only bundle. Reuses the SAME object files as the full bundle for the
# six shared translation units (one compile, two links) and compiles the
# kmod_info record a second time under its own identity, because the record's
# name must equal the bundle's CFBundleIdentifier.
#
.PHONY: gt-kext
gt-kext: $(BUILD_DIR)/$(GT_KEXT_BUNDLE)

$(BUILD_DIR)/$(GT_KEXT_BUNDLE): $(GT_MACOS_DIR)/$(GT_KEXT_NAME) $(GT_CONTENTS)/Info.plist
	@echo "built $@"
	@echo "*** OpenCore-injectable: depends on IOPCIFamily + KPIs only. ***"
	@echo "*** Do NOT enable together with $(KEXT_BUNDLE) (duplicate classes). ***"

$(GT_INFO_OBJECT): NV3050Probe_info.c Makefile
	@mkdir -p $(GT_BUILD_DIR)
	$(CC) $(CFLAGS) -DKEXT_BUNDLE_ID=$(GT_BUNDLE_ID) \
		'-DKEXT_BUNDLE_VERSION="$(GT_VERSION)"' -c $< -o $@

$(GT_MACOS_DIR)/$(GT_KEXT_NAME): $(GT_OBJECTS) $(GT_INFO_OBJECT)
	@mkdir -p $(GT_MACOS_DIR)
	$(CXX) $(LDFLAGS) -o $@ $(GT_OBJECTS) $(GT_INFO_OBJECT)
	$(call check-loadable,$@)

$(GT_CONTENTS)/Info.plist: IntelGtAccel-Info.plist Makefile
	@mkdir -p $(GT_CONTENTS)
	plutil -convert xml1 -o $@ $<
	@plutil -lint $@

.PHONY: nv-vbios-kext
nv-vbios-kext: $(NV_VBIOS_EXECUTABLE) $(NV_VBIOS_CONTENTS)/Info.plist
	@echo "built $(NV_VBIOS_KEXT_NAME).kext"

$(NV_VBIOS_INFO_OBJECT): NV3050Probe_info.c Makefile
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -DKEXT_BUNDLE_ID=$(NV_VBIOS_BUNDLE_ID) \
		'-DKEXT_BUNDLE_VERSION="$(NV_VBIOS_VERSION)"' -c $< -o $@

$(NV_VBIOS_EXECUTABLE): $(NV_VBIOS_OBJECTS) $(NV_VBIOS_INFO_OBJECT)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) -o $@ $(NV_VBIOS_OBJECTS) $(NV_VBIOS_INFO_OBJECT)
	$(call check-loadable,$@)

$(NV_VBIOS_CONTENTS)/Info.plist: NVVbiosCapture-Info.plist Makefile
	@mkdir -p $(@D)
	plutil -convert xml1 -o $@ $<
	@plutil -lint $@

clean:
	rm -rf $(BUILD_DIR)

#
# Kexts in /Library/Extensions must be owned root:wheel with no group or
# other write bits, or kmutil refuses to load them regardless of SIP state.
#
install: all
	sudo rm -rf $(INSTALL_DIR)/$(KEXT_BUNDLE)
	sudo cp -R $(BUILD_DIR)/$(KEXT_BUNDLE) $(INSTALL_DIR)/
	sudo chown -R root:wheel $(INSTALL_DIR)/$(KEXT_BUNDLE)
	sudo chmod -R 755 $(INSTALL_DIR)/$(KEXT_BUNDLE)
	@echo "installed to $(INSTALL_DIR)/$(KEXT_BUNDLE)"

uninstall: unload
	sudo rm -rf $(INSTALL_DIR)/$(KEXT_BUNDLE)

load:
	sudo kmutil load -p $(INSTALL_DIR)/$(KEXT_BUNDLE)

unload:
	-sudo kmutil unload -b $(BUNDLE_ID)

reload: unload install load

log:
	log stream --predicate 'eventMessage CONTAINS "NV3050Probe"' --level debug

ioreg:
	ioreg -p IOService -w0 -l -c $(KEXT_NAME)

#
# Preflight. Everything here is a precondition that produces a confusing
# failure later if it is not true.
#
check:
	@echo "macOS build : $$(sw_vers -buildVersion)"
	@echo "SDK         : $(SDK)"
	@echo "clang++     : $(CXX)"
	@echo -n "SIP         : "; csrutil status 2>/dev/null || echo "csrutil unavailable"
	@echo -n "boot-args   : "; nvram boot-args 2>/dev/null || echo "(none set)"
	@echo -n "KDK         : "; ls -d /Library/Developer/KDKs/* 2>/dev/null || echo "none installed"
	@echo -n "NVIDIA PCI  : "; ioreg -p IOService -n pci10de,* -w0 2>/dev/null | head -1 || echo "none found"

# Optional macOS userspace client; distinct flags from the kernel build.
# Its source lives in ../tools/ because it is a host tool, not kext code;
# -I . lets it find IntelGtBlitABI.h, which stays shared with the kext.
.PHONY: gt-blit-tool
gt-blit-tool: $(BUILD_DIR)/iggt-blit
$(BUILD_DIR)/iggt-blit: ../tools/iggt-blit.cpp IntelGtBlitABI.h
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(ARCH) -isysroot $(SDK) -std=c++17 -O2 -Wall -Wextra -I . \
		-framework IOKit -framework CoreFoundation -o $@ ../tools/iggt-blit.cpp

# Standalone GA107 observer. Keep its compile flags and objects independent
# of the combined driver's opt-in hardware and panic builds.
GA107_NAME := NVGa107Probe
GA107_DIR := $(BUILD_DIR)/ga107-probe
GA107_CONTENTS := $(BUILD_DIR)/$(GA107_NAME).kext/Contents
GA107_EXEC := $(GA107_CONTENTS)/MacOS/$(GA107_NAME)
GA107_OBJECTS := $(GA107_DIR)/NV3050Probe.o $(GA107_DIR)/module.o

.PHONY: ga107-probe
ga107-probe: $(GA107_EXEC) $(GA107_CONTENTS)/Info.plist

$(GA107_DIR)/NV3050Probe.o: NV3050Probe.cpp Makefile
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) -UPANIC_TEST -UPHASE4_ALLOW_WRITES -DNV_GA107_PASSIVE_PROBE -c $< -o $@

$(GA107_DIR)/module.o: NV3050Probe_info.c Makefile
	@mkdir -p $(@D)
	$(CC) $(CFLAGS) -DKEXT_BUNDLE_ID=local.nv3050.$(GA107_NAME) \
		'-DKEXT_BUNDLE_VERSION="0.1.0"' -c $< -o $@

$(GA107_EXEC): $(GA107_OBJECTS)
	@mkdir -p $(@D)
	$(CXX) $(LDFLAGS) -o $@ $^
	$(call check-loadable,$@)

$(GA107_CONTENTS)/Info.plist: NVGa107Probe-Info.plist Makefile
	@mkdir -p $(@D)
	plutil -convert xml1 -o $@ $<
	@plutil -lint $@

-include $(GA107_OBJECTS:.o=.d)
