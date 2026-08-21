# Compatibility (honest status)

| Subsystem | Status |
|---|---|
| MEM1/MEM2 and aliases | Working, bounds/alignment checked |
| Broadway integer | Partial: arithmetic, logical, rotate, compare, branch, common loads/stores, selected SPR |
| Broadway floating point | Early partial arithmetic/load/store/compare |
| Paired singles | Early two-lane arithmetic only |
| DOL / PPC32 BE ELF | Working for bounded loadable sections/segments and BSS |
| Scheduler / VI / IRQ | Working deterministic approximation |
| CP MMIO / GX FIFO | Partial status/control MMIO and CP/XF/BP command parsing |
| GX vertex input | Partial VCD/VAT direct position, normal, colors, and texcoords; indexed arrays not yet fetched |
| Software graphics | Points, lines/strips, triangles/strips/fans, and quads with interpolated vertex color |
| MMU/cache/exceptions | Not working (faults and syscall stop are diagnostic) |
| IOS/IPC/DSP/audio/input/disc/NAND | Not implemented |
| Web port | Working for bundled DOL CPU/memory/GX showcase; local file picker and canvas output |
| NAND import | Browser structure detection only; no title decryption/mount yet |
| Wii Menu | Not booting; requires user-owned dump plus major MMU/IOS/GX work |
| Commercial games | Not supported |
