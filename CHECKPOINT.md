# Checkpoint

## CURRENT WORKING FEATURES
C++20 build; bounded MEM1/MEM2 bus with aliases and MMIO; partial Broadway interpreter; DOL/ELF loaders; deterministic scheduler; VI interrupt; basic CP MMIO; CP/XF/BP GX FIFO parser; VCD/VAT-sized direct attributes; XF matrix-0 transform; software points, lines/strips, quads, triangles/strips/fans; interpolated vertex color; PPM export; CLI debugger. Three original prebuilt/reproducible homebrew DOLs exercise CPU, memory aliases, and GX. A zero-dependency web SDK independently loads/executes all three DOLs, rasterizes GX to canvas, accepts local DOLs, and detects user-owned NAND directory structure.

## CURRENT FAILURES
No MMU/cache/complete exception model. CPU instruction coverage is partial. GX indexed arrays, clipping, projection/viewport, depth, textures, blending, TEV, and XFB copies are absent. No IOS/IPC, audio/DSP, input, NAND or disc.

## LAST SUCCESSFUL TEST
`make test -j2`: seven native suites plus the Node web suite passed. CPU reported 2008 checks. Native GX verified VCD/VAT, 7 commands, 3 draws, 8 vertices, 2 triangles, 2 lines, and 1 point. All three bundled DOLs execute under both native and web cores; mailbox, aliases, GX strip/lines, and web framebuffer are asserted.

## NEXT IMPLEMENTATION TARGET
For Wii Menu progress: implement Broadway exception vectors/BAT translation, memory-backed GX indexed arrays, projection/clipping/depth/EFB-to-XFB, then structured IPC and minimum IOS/NAND HLE. Keep the web SDK API stable and eventually back it with the broader C++ core through WebAssembly.

## IMPORTANT ARCHITECTURE DECISIONS
Interpreter before JIT; centralized checked bus; deterministic event queue; software rasterizer; IOS HLE later; no proprietary assets. Bundled software is original CC0 synthetic homebrew with complete source generators.

## KNOWN BUGS
Floating-point FPSCR/rounding are incomplete. Decrementer does not yet vector an exception. VI period is approximate. GX clipping, projection, depth, BP blending, texture and TEV behavior are missing. Indexed vertex descriptors stop with an explicit unsupported-feature error rather than silently rendering wrong attributes.

## BUILD COMMAND
`make -j2` (or CMake commands in README)

## TEST COMMAND
`make test -j2`
