# Checkpoint

## CURRENT WORKING FEATURES
C++20 build; bounded MEM1/MEM2 bus with aliases and MMIO; partial Broadway interpreter; DOL/ELF loaders; deterministic scheduler; VI interrupt; basic CP MMIO; CP/XF/BP GX FIFO parser; VCD/VAT-sized direct attributes; XF matrix-0 transform; software points, lines/strips, quads, triangles/strips/fans; interpolated vertex color; PPM export; CLI debugger. Three original prebuilt/reproducible homebrew DOLs exercise CPU, memory aliases, and GX.

## CURRENT FAILURES
No MMU/cache/complete exception model. CPU instruction coverage is partial. GX indexed arrays, clipping, projection/viewport, depth, textures, blending, TEV, and XFB copies are absent. No IOS/IPC, audio/DSP, input, NAND or disc.

## LAST SUCCESSFUL TEST
`make test -j2`: seven suites passed. CPU reported 2008 checks. GX verified VCD/VAT, 7 commands, 3 draws, 8 vertices, 2 triangles, 2 lines, and 1 point. Three bundled DOLs executed and verified mailbox, cached/uncached aliasing, triangle strip, and line strip.

## NEXT IMPLEMENTATION TARGET
Connect GX to the memory bus for indexed attribute arrays, implement projection/viewport/clipping and depth buffer, then EFB copy/XFB behavior. In parallel expand PPC instruction vectors and architectural exceptions.

## IMPORTANT ARCHITECTURE DECISIONS
Interpreter before JIT; centralized checked bus; deterministic event queue; software rasterizer; IOS HLE later; no proprietary assets. Bundled software is original CC0 synthetic homebrew with complete source generators.

## KNOWN BUGS
Floating-point FPSCR/rounding are incomplete. Decrementer does not yet vector an exception. VI period is approximate. GX clipping, projection, depth, BP blending, texture and TEV behavior are missing. Indexed vertex descriptors stop with an explicit unsupported-feature error rather than silently rendering wrong attributes.

## BUILD COMMAND
`make -j2` (or CMake commands in README)

## TEST COMMAND
`make test -j2`
