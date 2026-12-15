SDK := $(shell xcrun --sdk macosx --show-sdk-path)
TEST_FLAGS := -std=c++17 -Wall -Wextra -Werror -O2
FRAMEWORKS := -framework Foundation -framework IOKit -framework Metal

.PHONY: test replay test-live
test: build/test-connection
	./$<

replay: build/replay
	./$<
	./$< --icl
	./$< --texture

test-live: replay
	./build/replay --blit
	./build/replay --reverse

build/test-connection: test-connection.cpp IntelGtConnection.hpp IntelGtResource.hpp IntelGtBlitPlan.hpp Makefile
	mkdir -p build
	xcrun clang++ $(TEST_FLAGS) -fsanitize=address,undefined $< -o $@

build/libReplay.dylib: replay.cpp transfer.mm IntelGtConnection.hpp IntelGtResource.hpp IntelGtBlitPlan.hpp Makefile
	mkdir -p build
	xcrun clang++ $(TEST_FLAGS) -fblocks -fobjc-arc -dynamiclib $< transfer.mm $(FRAMEWORKS) -install_name '@executable_path/libReplay.dylib' -o $@

build/replay: probe-ioaccel.mm build/libReplay.dylib IntelGtConnection.hpp Makefile
	xcrun clang++ $(TEST_FLAGS) -fobjc-arc -DIGGT_REPLAY $< build/libReplay.dylib $(FRAMEWORKS) -o $@

build/probe-ioaccel: probe-ioaccel.mm IntelGtConnection.hpp Makefile
	mkdir -p build
	xcrun clang++ $(TEST_FLAGS) -fobjc-arc $< $(FRAMEWORKS) -o $@
	codesign --force --sign - --options library $@
