# Checkpoint

## CURRENT WORKING FEATURES
C++20 build; bounded MEM1/MEM2 bus with aliases and MMIO; partial Broadway interpreter; DOL/ELF loaders; deterministic scheduler; VI interrupt; CP/XF/BP GX FIFO parser; direct colored-triangle software rasterizer; PPM export; CLI debugger.

## CURRENT FAILURES
No MMU/cache/complete exception model. CPU instruction coverage is partial. GX VCD/VAT is constrained. No TEV/textures/XFB, IOS/IPC, audio/DSP, input, NAND or disc.

## LAST SUCCESSFUL TEST
`make test -j2`: six suites passed; CPU reported 2008 checks; synthetic GX reported 2 commands, 1 draw, 3 vertices; integrated VI IRQ/mailbox passed.

## NEXT IMPLEMENTATION TARGET
General CP VCD/VAT vertex decoding, triangle strips/fans/quads, XF matrix transform, then EFB copy/XFB behavior. In parallel expand PPC instruction vectors and architectural exceptions.

## IMPORTANT ARCHITECTURE DECISIONS
Interpreter before JIT; centralized checked bus; deterministic event queue; software rasterizer; IOS HLE later; no proprietary assets.

## KNOWN BUGS
Floating-point FPSCR/rounding are incomplete. Decrementer does not yet vector an exception. VI period is approximate. GX clear-color BP interpretation is test-oriented.

## BUILD COMMAND
`make -j2` (or CMake commands in README)

## TEST COMMAND
`make test -j2`
