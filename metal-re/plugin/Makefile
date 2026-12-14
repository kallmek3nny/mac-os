ABI_HEADERS ?= ../../codex-experiments/own-driver-compute-queue-20261206/inputs/phase0-kext
RCS_ABI_HEADERS ?= ../../codex-experiments/render-engine-proof-v6-20261205
TRACE_SOURCE ?= ../tools/trace-metal-discovery.m
IGA_INC ?= /Users/kenny/rcs-experiments/intel-rcs3d-20261208.FbjPRG/intel-graphics-compiler-igc-1.0.17791.18/visa/iga/IGALibrary/api
IGA_LIB ?= /Users/kenny/rcs-experiments/intel-rcs3d-20261208.FbjPRG/build/IGALibrary/libiga_s64.a
NAME := IntelGtMetalDevice
CONTENTS := build/$(NAME).bundle/Contents
FLAGS := -fobjc-arc -Wall -Wextra -Werror -I"$(ABI_HEADERS)" -I"$(RCS_ABI_HEADERS)"
FRAMEWORKS := -framework Foundation -framework IOKit -framework Metal -framework IOSurface
ENCODER_SOURCES := IntelGtMetalCompute.m IntelGtMetalClear.m IntelGtImageKernels.m IntelGtRenderBox.m
DEVICE_SOURCES := IntelGtMetalDevice.m $(ENCODER_SOURCES)
DEVICE_HEADERS := IntelGtMetalCompute.h IntelGtMetalClear.h IntelGtTextureTiles.h IntelGtImageKernels.h IntelGtRenderBox.h IntelGtShaderCompiler.h IntelGtAirCompiler.h $(ABI_HEADERS)/IntelGtBlitABI.h $(RCS_ABI_HEADERS)/IntelGtRcsTriangleABI.h $(RCS_ABI_HEADERS)/IntelGtRcs3dRenderABI.h $(RCS_ABI_HEADERS)/IntelGtRcs3dHighResABI.h $(RCS_ABI_HEADERS)/IntelGtRcsFullMetalABI.h

.PHONY: all test test-live test-app test-app-installed
all: $(CONTENTS)/MacOS/$(NAME) $(CONTENTS)/Info.plist build/probe build/compute build/clear build/triangle build/rcs-triangle build/rcs-3d-suite build/live-cube build/full-metal-demo build/system-metal-suite build/metal-window-app build/probe-metallib-air build/probe-quartzcore-metal build/trace.dylib

test: all build/test-device build/test-compute
	./build/test-device "$(CURDIR)/build/$(NAME).bundle"
	./build/test-compute

# Requires the Stage 4 multi-client bridge. Exercise the local bundle explicitly.
test-live: test build/test-device-admission build/probe-surface build/probe-stencil build/probe-queues build/probe-desktop build/probe-order build/probe-filter build/probe-renderbox build/probe-swiftui build/no-metal.bundle build/exchange-local.app/Contents/MacOS/exchange
	./build/test-device-admission "$(CURDIR)/build/$(NAME).bundle"
	./build/probe-surface "$(CURDIR)/$(CONTENTS)/MacOS/$(NAME)"
	./build/probe-stencil "$(CURDIR)/$(CONTENTS)/MacOS/$(NAME)"
	./build/probe-queues "$(CURDIR)/$(CONTENTS)/MacOS/$(NAME)"
	./build/probe-desktop "$(CURDIR)/$(CONTENTS)/MacOS/$(NAME)"
	./build/probe-order "$(CURDIR)/$(CONTENTS)/MacOS/$(NAME)"
	./build/exchange-local.app/Contents/MacOS/exchange
	./build/probe-filter "$(CURDIR)/$(CONTENTS)/MacOS/$(NAME)"
	./build/probe-renderbox "$(CURDIR)/$(CONTENTS)/MacOS/$(NAME)"
	./build/probe-swiftui "$(CURDIR)/$(CONTENTS)/MacOS/$(NAME)"

build/no-metal.bundle: $(DEVICE_SOURCES) $(DEVICE_HEADERS) build/IntelGtShaderCompiler.o build/IntelGtAirCompiler.o
	mkdir -p build
	xcrun clang $(FLAGS) -DIGGT_TEST_NO_METAL -bundle $(DEVICE_SOURCES) build/IntelGtShaderCompiler.o build/IntelGtAirCompiler.o "$(IGA_LIB)" -lc++ $(FRAMEWORKS) -o $@

build/probe-own-window.o: probe-own-window.m probe-own-window.h
	mkdir -p build
	xcrun clang $(FLAGS) -c $< -o $@

build/probe-swiftui: probe-swiftui.swift build/probe-own-window.o
	mkdir -p build
	xcrun swiftc -swift-version 6 -warnings-as-errors -import-objc-header probe-own-window.h $^ -framework ScreenCaptureKit -o $@

build/probe-queues: probe-queues.m $(DEVICE_HEADERS)
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/probe-desktop: probe-desktop.m $(DEVICE_HEADERS)
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -framework QuartzCore -framework CoreGraphics -o $@

build/probe-order: probe-order.m $(DEVICE_HEADERS)
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

# Set AIR_FIXTURE to the same air_scale_add archive used by probe-metallib-air.
APP_CONTENTS := build/Compute.app/Contents
$(APP_CONTENTS)/MacOS/Compute: probe-app.m probe-device.h Makefile
	mkdir -p $(@D)
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

test-app: $(CONTENTS)/MacOS/$(NAME) $(CONTENTS)/Info.plist
test-app test-app-installed: $(APP_CONTENTS)/MacOS/Compute
	test -f "$(AIR_FIXTURE)"
	mkdir -p $(APP_CONTENTS)/Resources
	cp "$(AIR_FIXTURE)" $(APP_CONTENTS)/Resources/default.metallib
	./$(APP_CONTENTS)/MacOS/Compute $(if $(filter test-app,$@),"$(CURDIR)/$(CONTENTS)/MacOS/$(NAME)")

build/exchange-local.app/Contents/MacOS/exchange: EXCHANGE_FLAGS = '-DIGGT_TEST_IMAGE="$(CURDIR)/$(CONTENTS)/MacOS/$(NAME)"'
build/exchange-local.app/Contents/MacOS/exchange: $(CONTENTS)/MacOS/$(NAME)
build/exchange-local.app/Contents/MacOS/exchange build/exchange.app/Contents/MacOS/exchange: probe-exchange.m build-exchange.py probe-device.h $(DEVICE_HEADERS) Makefile
	mkdir -p build
	xcrun clang $(FLAGS) $(EXCHANGE_FLAGS) probe-exchange.m $(FRAMEWORKS) -o $(@D:%.app/Contents/MacOS=%)
	python3 build-exchange.py $(@D:%.app/Contents/MacOS=%)

build/probe-filter: probe-filter.m
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -framework CoreImage -framework CoreGraphics -o $@

build/probe-renderbox: probe-renderbox.m
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/probe-window-pixels: probe-window-pixels.m build/probe-own-window.o $(DEVICE_HEADERS)
	mkdir -p build
	xcrun clang $(FLAGS) $< build/probe-own-window.o $(FRAMEWORKS) -framework AppKit -framework QuartzCore -framework ScreenCaptureKit -framework CoreGraphics -o $@

build/Compositor: IntelGtCompositor.m IntelGtCompositor.h probe-device.h $(DEVICE_HEADERS)
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/SurfaceApp: probe-compositor.m IntelGtCompositor.h build/probe-own-window.o
	xcrun clang $(FLAGS) $< build/probe-own-window.o -framework Foundation -framework IOSurface -framework AppKit -framework QuartzCore -framework ScreenCaptureKit -framework CoreGraphics -o $@

.PHONY: test-compositor
test-compositor: build/SurfaceApp.app/Contents/MacOS/SurfaceApp
	./$<

build/SurfaceApp.app/Contents/MacOS/SurfaceApp: build/SurfaceApp build/Compositor build-compositor.py Makefile
	python3 build-compositor.py build/SurfaceApp build/Compositor

build/test-device-admission: test-device-admission.m
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/probe-surface: probe-surface.m
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -framework CoreVideo -o $@

build/probe-stencil: probe-stencil.m $(DEVICE_HEADERS)
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/IntelGtShaderCompiler.o: IntelGtShaderCompiler.mm IntelGtShaderCompiler.h
	mkdir -p build
	xcrun clang++ -std=c++17 -O2 -Wall -Wextra -Werror -I"$(IGA_INC)" -c $< -o $@

build/IntelGtAirCompiler.o: IntelGtAirCompiler.mm IntelGtAirCompiler.h IntelGtShaderCompiler.h
	mkdir -p build
	xcrun clang++ -std=c++17 -O2 -Wall -Wextra -Werror -I"$(IGA_INC)" -c $< -o $@

$(CONTENTS)/MacOS/$(NAME): $(DEVICE_SOURCES) $(DEVICE_HEADERS) build/IntelGtShaderCompiler.o build/IntelGtAirCompiler.o
	mkdir -p $(CONTENTS)/MacOS
	xcrun clang $(FLAGS) -bundle $(DEVICE_SOURCES) build/IntelGtShaderCompiler.o build/IntelGtAirCompiler.o "$(IGA_LIB)" -lc++ $(FRAMEWORKS) -o $@

$(CONTENTS)/Info.plist: Info.plist
	mkdir -p $(CONTENTS)
	plutil -convert xml1 -o $@ $<
	plutil -lint $@

build/probe: probe-device.m probe-device.h
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/compute: probe-compute.m probe-device.h IntelGtMetalCompute.h $(ABI_HEADERS)/IntelGtBlitABI.h
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/clear: probe-clear.m
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/triangle: probe-triangle.m IntelGtMetalCompute.h IntelGtMetalClear.h $(ABI_HEADERS)/IntelGtBlitABI.h
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/rcs-triangle: probe-rcs-triangle.m IntelGtMetalCompute.h IntelGtMetalClear.h $(ABI_HEADERS)/IntelGtBlitABI.h $(RCS_ABI_HEADERS)/IntelGtRcsTriangleABI.h
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/rcs-3d-suite: probe-3d-suite.m IntelGtMetalCompute.h IntelGtMetalClear.h $(ABI_HEADERS)/IntelGtBlitABI.h $(RCS_ABI_HEADERS)/IntelGtRcsTriangleABI.h $(RCS_ABI_HEADERS)/IntelGtRcs3dRenderABI.h
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/live-cube: probe-live-cube.m IntelGtMetalCompute.h IntelGtMetalClear.h $(ABI_HEADERS)/IntelGtBlitABI.h $(RCS_ABI_HEADERS)/IntelGtRcsTriangleABI.h $(RCS_ABI_HEADERS)/IntelGtRcs3dRenderABI.h $(RCS_ABI_HEADERS)/IntelGtRcs3dHighResABI.h $(RCS_ABI_HEADERS)/IntelGtRcsFullMetalABI.h
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/full-metal-demo: probe-full-metal.m IntelGtMetalCompute.h IntelGtMetalClear.h $(ABI_HEADERS)/IntelGtBlitABI.h $(RCS_ABI_HEADERS)/IntelGtRcsTriangleABI.h $(RCS_ABI_HEADERS)/IntelGtRcs3dRenderABI.h $(RCS_ABI_HEADERS)/IntelGtRcs3dHighResABI.h $(RCS_ABI_HEADERS)/IntelGtRcsFullMetalABI.h
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/system-metal-suite: probe-system-metal.m IntelGtMetalCompute.h IntelGtMetalClear.h $(ABI_HEADERS)/IntelGtBlitABI.h $(RCS_ABI_HEADERS)/IntelGtRcsFullMetalABI.h
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -framework CoreImage -framework CoreVideo -framework QuartzCore -framework SceneKit -o $@

build/metal-window-app: probe-window-metal.m IntelGtMetalCompute.h IntelGtMetalClear.h $(ABI_HEADERS)/IntelGtBlitABI.h $(RCS_ABI_HEADERS)/IntelGtRcsFullMetalABI.h
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -framework AppKit -framework QuartzCore -o $@

build/probe-metallib-air: probe-metallib-air.m IntelGtAirCompiler.h build/IntelGtAirCompiler.o build/IntelGtShaderCompiler.o
	mkdir -p build
	xcrun clang $(FLAGS) probe-metallib-air.m build/IntelGtAirCompiler.o build/IntelGtShaderCompiler.o "$(IGA_LIB)" -lc++ $(FRAMEWORKS) -o $@

build/probe-quartzcore-metal: probe-quartzcore-metal.m
	mkdir -p build
	xcrun clang $(FLAGS) probe-quartzcore-metal.m $(FRAMEWORKS) -framework QuartzCore -framework CoreGraphics -o $@

build/trace.dylib: $(TRACE_SOURCE)
	mkdir -p build
	xcrun clang -Wall -Wextra -Werror -DTRACE_IOKIT -dynamiclib $< $(FRAMEWORKS) -o $@

build/test-device: test-device.m IntelGtMetalCompute.h $(ABI_HEADERS)/IntelGtBlitABI.h $(RCS_ABI_HEADERS)/IntelGtRcsFullMetalABI.h
	mkdir -p build
	xcrun clang $(FLAGS) $< $(FRAMEWORKS) -o $@

build/test-compute: test-compute.m $(ENCODER_SOURCES) build/IntelGtShaderCompiler.o build/IntelGtAirCompiler.o $(DEVICE_HEADERS)
	mkdir -p build
	xcrun clang $(FLAGS) -DIOServiceOpen=IGGTMockOpen -DIOServiceClose=IGGTMockClose \
	    -DIOConnectCallStructMethod=IGGTMockSubmit -DIOConnectMapMemory64=IGGTMockMap -DIOConnectUnmapMemory64=IGGTMockUnmap \
	    test-compute.m $(ENCODER_SOURCES) build/IntelGtShaderCompiler.o build/IntelGtAirCompiler.o "$(IGA_LIB)" -lc++ $(FRAMEWORKS) -o $@
