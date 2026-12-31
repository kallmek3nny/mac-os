SDK := $(shell xcrun --sdk macosx --show-sdk-path)
TEST_FLAGS := -std=c++17 -Wall -Wextra -Werror -O2
FRAMEWORKS := -framework Foundation -framework IOKit -framework IOSurface -framework QuartzCore -framework AppKit -framework Metal -framework SceneKit -framework CoreImage
ABI_DIR ?= ../../../codex-experiments/render-engine-proof-v6-20261205
COMPILER_DIR ?= ../../plugin
IGA_INC ?= /Users/kenny/rcs-experiments/intel-rcs3d-20261208.FbjPRG/intel-graphics-compiler-igc-1.0.17791.18/visa/iga/IGALibrary/api
IGA_LIB ?= /Users/kenny/rcs-experiments/intel-rcs3d-20261208.FbjPRG/build/IGALibrary/libiga_s64.a
ifneq ($(wildcard $(IGA_LIB)),)
IGA_FLAGS := -DIGGT_HAS_IGA -I"$(IGA_INC)"
IGA_LINK  := "$(IGA_LIB)"
endif
PLUGIN ?= /Library/GPUBundles/IntelGtMetalDevice.bundle/Contents/MacOS/IntelGtMetalDevice
FIXED_SHA := aaecd5635b6810c22a1ee38a697545d778cdf210b3e611f5dc7334537d9b5fed
HEADERS := IntelGtConnection.hpp IntelGtResource.hpp IntelGtBlitPlan.hpp IntelGtComputePlan.hpp IntelGtRenderPlan.hpp IntelGtGen11Translate.hpp IntelGtTranslatorABI.h
FIXED := $(HEADERS) IntelGtExecution.hpp $(wildcard IntelGtVerboseArt.hpp) build/IntelGtFixedKernels.hpp $(ABI_DIR)/IntelGtRcsFullMetalABI.h
GT_DIR ?= ../phase0-kext
MACHO_CHECK ?= ../../../tools/check-kext-macho.py
KC_SYMBOLS ?= ../../../tools/kc_symbols.py
KFLAGS := -arch x86_64 -isysroot $(SDK) -mkernel -fapple-kext -fno-builtin -fno-common \
          -fno-exceptions -fno-rtti -fno-stack-protector -nostdinc -nostdinc++ \
          -DKERNEL -DKERNEL_PRIVATE -DDRIVER_PRIVATE -DAPPLE -DNeXT \
          -isystem $(SDK)/System/Library/Frameworks/Kernel.framework/Headers \
          -I"$(GT_DIR)" -Ibuild $(TEST_FLAGS) -Wno-error=deprecated-declarations -Wframe-larger-than=2048

.PHONY: test replay test-live test-direct locked-probes
test: build/test-connection
	./$<

replay: build/replay
	./$<
	./$< --icl
	./$< --texture

test-live: replay
	./build/replay --blit
	./build/replay --reverse

test-direct: build/replay-direct
	./$< --blit
	./$< --reverse
	./$< --texture
	./$< --iosurface
	./$< --1080p
	./$< --formats
	./$< --render-pso
	./$< --cametallayer
	./$< --compute
	./$< --render-3d

build/generate-kernels: generate-kernels.cpp IntelGtKernels.h $(COMPILER_DIR)/IntelGtShaderCompiler.h Makefile
	mkdir -p build
	xcrun clang++ $(TEST_FLAGS) -I"$(COMPILER_DIR)" $< $(FRAMEWORKS) -o $@

build/IntelGtFixedKernels.hpp: build/generate-kernels $(PLUGIN)
	./$< "$(PLUGIN)" > $@.tmp
	echo "$(FIXED_SHA)  $@.tmp" | shasum -a 256 -c -
	mv $@.tmp $@

build/libDirect.dylib: replay.cpp transfer-direct.cpp $(FIXED) Makefile
	xcrun clang++ $(TEST_FLAGS) $(IGA_FLAGS) -Ibuild -I"$(ABI_DIR)" -fblocks -dynamiclib $< transfer-direct.cpp $(IGA_LINK) $(FRAMEWORKS) -install_name '@executable_path/libDirect.dylib' -o $@

build/replay-direct: probe-ioaccel.mm build/libDirect.dylib IntelGtConnection.hpp Makefile
	xcrun clang++ $(TEST_FLAGS) -fobjc-arc -DIGGT_REPLAY $< build/libDirect.dylib $(FRAMEWORKS) -o $@

locked-probes: build/verify-compositor build/verify-atlas build/verify-layer-scroll build/verify-web-surfaces build/verify-clock build/verify-buffers build/test-glyph-rows build/test-plane-upload
	./build/verify-compositor --map-self-test
	./build/verify-clock --self-test
	./build/test-glyph-rows
	./build/test-plane-upload

build/test-plane-upload: test-plane-upload.cpp IntelGtPlaneUpload.hpp Makefile
	@mkdir -p build
	xcrun clang++ $(TEST_FLAGS) $< -o $@

build/verify-web-surfaces: IntelGtPlaneUpload.hpp

build/test-glyph-rows: test-glyph-rows.cpp verify-glyph-rows.hpp Makefile
	@mkdir -p build
	xcrun clang++ $(TEST_FLAGS) $< -o $@

build/verify-compositor: verify-glyph-rows.hpp

build/verify-%: verify-%.mm Makefile
	@mkdir -p build
	xcrun clang++ $(TEST_FLAGS) -fobjc-arc $< $(FRAMEWORKS) -framework ImageIO -framework CoreGraphics -framework WebKit -framework MapKit -framework CoreLocation -o $@

build/test-connection: test-connection.cpp $(HEADERS) Makefile
	mkdir -p build
	xcrun clang++ $(TEST_FLAGS) -fsanitize=address,undefined $< -o $@

build/libReplay.dylib: replay.cpp transfer.mm IntelGtKernels.h $(HEADERS) Makefile
	mkdir -p build
	xcrun clang++ $(TEST_FLAGS) -fblocks -fobjc-arc -dynamiclib $< transfer.mm $(FRAMEWORKS) -install_name '@executable_path/libReplay.dylib' -o $@

build/replay: probe-ioaccel.mm build/libReplay.dylib IntelGtConnection.hpp Makefile
	xcrun clang++ $(TEST_FLAGS) -fobjc-arc -DIGGT_REPLAY $< build/libReplay.dylib $(FRAMEWORKS) -o $@

build/probe-ioaccel: probe-ioaccel.mm IntelGtConnection.hpp Makefile
	mkdir -p build
	xcrun clang++ $(TEST_FLAGS) -fobjc-arc $< $(FRAMEWORKS) -o $@
	codesign --force --sign - --options library $@

build/iggt-shaderd: iggt-shaderd.cpp $(HEADERS) Makefile
	mkdir -p build
	xcrun clang++ $(TEST_FLAGS) $(IGA_FLAGS) $< $(IGA_LINK) -framework CoreFoundation -framework IOKit -o $@
	codesign --force --sign - $@

.PHONY: kernel test-service check-kernel
build/IntelGtNativeTest.o: IntelGtNativeTest.cpp $(GT_DIR)/IntelGtBringup.hpp $(FIXED) Makefile
	echo "$(FIXED_SHA)  build/IntelGtFixedKernels.hpp" | shasum -a 256 -c -
	xcrun clang++ $(KFLAGS) -MMD -c $< -o $@

-include build/IntelGtNativeTest.d

kernel: build/IntelGtNativeTest.o Info.plist build-native.py
	python3 -B build-native.py "$(GT_DIR)" "$(MACHO_CHECK)" "$(KC_SYMBOLS)"

build/test-service: test-service.cpp transfer-direct.cpp IntelGtNativeTest.cpp $(FIXED) Makefile
	xcrun clang++ $(TEST_FLAGS) -Ibuild -I"$(ABI_DIR)" -fsanitize=address,undefined $< transfer-direct.cpp $(FRAMEWORKS) -o $@

test-service: build/test-service
	./$<

check-kernel: test test-service kernel build/probe-ioaccel build/iggt-shaderd
	codesign --verify --strict build/probe-ioaccel
	codesign --verify --strict build/iggt-shaderd
