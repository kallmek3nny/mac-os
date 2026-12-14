SDK := $(shell xcrun --sdk macosx --show-sdk-path)
KEXT_SOURCE ?= ../../../phase0-kext
MACHO_CHECK ?= ../../../tools/check-kext-macho.py
NAME := IntelGtPipeTiming
CONTENTS := build/$(NAME).kext/Contents
FLAGS := -arch x86_64 -isysroot $(SDK) -mkernel -fno-builtin -fno-common \
         -fno-stack-protector -nostdinc -DKERNEL -DKERNEL_PRIVATE -DDRIVER_PRIVATE \
         -DAPPLE -DNeXT -isystem $(SDK)/System/Library/Frameworks/Kernel.framework/Headers \
         -I"$(KEXT_SOURCE)" -O2 -Wall -Wextra -Werror

.PHONY: all check check-presenter
all: $(CONTENTS)/MacOS/$(NAME) $(CONTENTS)/Info.plist

build/timing.o: $(NAME).cpp PipeTiming.hpp $(KEXT_SOURCE)/IntelTiming.hpp Makefile
	mkdir -p build
	xcrun clang++ $(FLAGS) -fapple-kext -fno-rtti -fno-exceptions -nostdinc++ -std=c++17 -c $< -o $@

build/module.o: $(KEXT_SOURCE)/NV3050Probe_info.c Makefile
	mkdir -p build
	xcrun clang $(FLAGS) -DKEXT_BUNDLE_ID=local.nv3050.$(NAME) '-DKEXT_BUNDLE_VERSION="0.1.0"' -c $< -o $@

$(CONTENTS)/MacOS/$(NAME): build/timing.o build/module.o
	mkdir -p $(CONTENTS)/MacOS
	xcrun clang++ -arch x86_64 -isysroot $(SDK) -nostdlib -Xlinker -kext -lkmod -lcc_kext $^ -o $@

$(CONTENTS)/Info.plist: Info.plist
	mkdir -p $(CONTENTS)
	plutil -convert xml1 -o $@ $<
	plutil -lint $@

check-presenter:
	python3 test-presenter.py

check: all check-presenter
	python3 test-pipe-timing.py
	python3 $(MACHO_CHECK) build/$(NAME).kext --opencore
	nm -gjU /System/Library/Kernels/kernel > build/kernel.exports
	nm -ju $(CONTENTS)/MacOS/$(NAME) > build/timing.imports
	python3 -c 'from pathlib import Path as P; need=set(P("build/timing.imports").read_text().split()); have=set(P("build/kernel.exports").read_text().split()); print(len(need),"kernel imports, missing:",sorted(need-have)); exit(1 if not need or need-have else 0)'
