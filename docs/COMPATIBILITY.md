# Compatibility (honest status)

| Subsystem | Status |
|---|---|
| MEM1/MEM2 and aliases | Working, bounds/alignment checked |
| Broadway integer | Partial: arithmetic, logical, rotate, compare, branch, common loads/stores, selected SPR |
| Broadway floating point | Early partial arithmetic/load/store/compare |
| Paired singles | Early two-lane arithmetic only |
| DOL / PPC32 BE ELF | Working for bounded loadable sections/segments and BSS |
| Scheduler / VI / IRQ | Working deterministic approximation |
| GX FIFO | Partial CP/XF/BP command parsing |
| Software graphics | Constrained direct colored triangles |
| MMU/cache/exceptions | Not working (faults and syscall stop are diagnostic) |
| IOS/IPC/DSP/audio/input/disc/NAND | Not implemented |
| Commercial games | Not supported |
