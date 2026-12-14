SDK := $(shell xcrun --sdk macosx --show-sdk-path)
KEXT_SOURCE ?= ../../../phase0-kext
MACHO_CHECK ?= ../../../tools/check-kext-macho.py
NAME := IntelGtPanel
CONTENTS := build/$(NAME).kext/Contents
FLAGS := -arch x86_64 -isysroot $(SDK) -mkernel -fno-builtin -fno-common \
         -fno-stack-protector -nostdinc -DKERNEL -DKERNEL_PRIVATE -DDRIVER_PRIVATE \
         -DAPPLE -DNeXT -isystem $(SDK)/System/Library/Frameworks/Kernel.framework/Headers \
         -I"$(KEXT_SOURCE)" -I../pipe-timing -O2 -Wall -Wextra -Werror
CXXFLAGS := $(FLAGS) -fapple-kext -fno-rtti -fno-exceptions -nostdinc++ -std=c++17 -Wno-error=deprecated-declarations

.PHONY: all check
all: $(CONTENTS)/MacOS/$(NAME) $(CONTENTS)/Info.plist

build/panel.o: $(NAME).cpp PanelVBL.hpp ../pipe-timing/PipeTiming.hpp Makefile
	mkdir -p build
	xcrun clang++ $(CXXFLAGS) -MMD -c $< -o $@

build/presenter.o: $(KEXT_SOURCE)/IntelFbPresentProbe.cpp Makefile
	mkdir -p build
	xcrun clang++ $(CXXFLAGS) -MMD -c $< -o $@

-include build/panel.d build/presenter.d

build/module.o: $(KEXT_SOURCE)/NV3050Probe_info.c Makefile
	mkdir -p build
	xcrun clang $(FLAGS) -DKEXT_BUNDLE_ID=local.nv3050.$(NAME) '-DKEXT_BUNDLE_VERSION="0.1.0"' -c $< -o $@

$(CONTENTS)/MacOS/$(NAME): build/panel.o build/presenter.o build/module.o
	mkdir -p $(CONTENTS)/MacOS
	xcrun clang++ -arch x86_64 -isysroot $(SDK) -nostdlib -Xlinker -kext -lkmod -lcc_kext $^ -o $@

$(CONTENTS)/Info.plist: Info.plist
	mkdir -p $(CONTENTS)
	plutil -convert xml1 -o $@ $<
	plutil -lint $@

check: all
	python3 $(MACHO_CHECK) build/$(NAME).kext
	python3 test-panel.py
