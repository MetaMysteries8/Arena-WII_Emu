CXX ?= g++
CXXFLAGS ?= -std=c++20 -O2 -Wall -Wextra -Wpedantic -Wconversion -Isrc
CORE = src/memory/bus.cpp src/cpu/ppc.cpp src/loader/dol.cpp src/loader/elf.cpp src/core/scheduler.cpp src/hardware/interrupts.cpp src/hardware/vi.cpp src/gpu/gx.cpp src/core/system.cpp
TESTS = bus cpu loader scheduler gx system homebrew
.PHONY: all test web-test clean
all: arena-wii-emu
arena-wii-emu: $(CORE) src/frontend/main.cpp
	$(CXX) $(CXXFLAGS) $^ -o $@
test: $(addprefix test_,$(TESTS))
	@set -e; for t in $(TESTS); do ./test_$$t; done
	@$(MAKE) web-test
web-test:
	@cd web && npm test
$(addprefix test_,$(TESTS)): test_%: tests/test_%.cpp $(CORE)
	$(CXX) $(CXXFLAGS) $^ -o $@
clean:
	rm -f arena-wii-emu $(addprefix test_,$(TESTS)) gx_test.ppm
