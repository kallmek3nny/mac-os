SDK := $(shell xcrun --sdk macosx --show-sdk-path)
HEADERS := $(SDK)/System/Library/Frameworks/Kernel.framework/Headers
KMOD_SOURCE ?= ../../../../phase0-kext/NV3050Probe_info.c
NAME := IntelGtNativeAccelerator
CONTENTS := build/$(NAME).kext/Contents
FLAGS := -arch x86_64 -isysroot $(SDK) -mkernel -fno-builtin -fno-common \
         -fno-stack-protector -nostdinc -DKERNEL -DKERNEL_PRIVATE -DDRIVER_PRIVATE \
         -DAPPLE -DNeXT -isystem $(HEADERS) -O2 -Wall -Wextra -Werror

.PHONY: all clean
all: $(CONTENTS)/MacOS/$(NAME) $(CONTENTS)/Info.plist
	codesign --force --sign - build/$(NAME).kext
	codesign --verify --strict build/$(NAME).kext

build/bridge.o: IntelGtNativeAccelerator.cpp IntelGtAGDCProtocol.hpp
	mkdir -p build
	xcrun clang++ $(FLAGS) -fapple-kext -fno-rtti -fno-exceptions -nostdinc++ -std=c++17 -c $< -o $@

build/module.o: $(KMOD_SOURCE)
	mkdir -p build
	xcrun clang $(FLAGS) -Wno-unused-parameter -DKEXT_BUNDLE_ID=local.nv3050.$(NAME) \
	    '-DKEXT_BUNDLE_VERSION="0.1.0"' -c $< -o $@

$(CONTENTS)/MacOS/$(NAME): build/bridge.o build/module.o
	mkdir -p $(CONTENTS)/MacOS
	xcrun clang++ -arch x86_64 -isysroot $(SDK) -nostdlib -Xlinker -kext -lkmod -lcc_kext $^ -o $@

$(CONTENTS)/Info.plist: Info.plist
	mkdir -p $(CONTENTS)
	plutil -convert xml1 -o $@ $<
	plutil -lint $@

clean:
	rm -rf build
