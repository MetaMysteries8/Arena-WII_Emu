# Wii hardware research notes

This document records the public references used to avoid inventing hardware behavior. Implementation is original; external emulator cores and Nintendo binaries are not used.

## Primary references

- IBM, **PowerPC Microprocessor Family: The Programming Environments Manual**, Book I–III (IBM public manuals). Instruction formats, CR/XER behavior, branches, exceptions, storage and big-endian operation.
- IBM, **PowerPC 750CL RISC Microprocessor User's Manual**. Broadway is commonly documented as a Wii-customized 750CL-family core; exact undocumented custom behavior remains uncertain.
- WiiBrew, **Hardware/Broadway**, **Memory Map**, **Hardware**, **Video Interface**, **Processor Interface**, **IPC**, **Hollywood**, **Starlet**, **IOS**, **Wiimote**, and **Boot process**: https://wiibrew.org/wiki/Hardware and linked pages.
- WiiBrew, **DOL** and **ELF** executable format pages: https://wiibrew.org/wiki/DOL and https://wiibrew.org/wiki/ELF
- devkitPro/libogc public headers and documentation: https://github.com/devkitPro/libogc — public register constants and the software-visible GX API contract. Headers are a behavioral reference, not copied implementation.
- **Yet Another GameCube Documentation (YAGCD)**: https://www.gc-forever.com/yagcd/ — Flipper/GX CP, XF, BP, FIFO, VI, AI, DSP, EXI, SI and DI. Wii Hollywood retains substantial GameCube compatibility but is not identical.
- WiiBrew, **Wii disc** and **Wii filesystem** pages for partition/TMD/FST layout. Encrypted content needs user-owned keys; this project will never ship them.
- ARM, **ARM926EJ-S Technical Reference Manual**, for Starlet's ARM9 pipeline, CP15/MMU and exception model.

## Findings by subsystem

### Broadway / PowerPC
Broadway is a big-endian 32-bit PowerPC CPU in the 750 family, reported near 729 MHz. Architectural state includes 32 GPRs, 32 FPRs, CR, XER, LR, CTR, MSR, FPSCR, time base, decrementer, and SPRs. GameCube/Wii software relies on Gekko-derived paired-single SIMD instructions, represented here as two lanes per FPR. The current interpreter intentionally implements only documented operations listed in compatibility.

Exceptions use fixed vectors controlled by MSR/IP and save state in SRR0/SRR1. BATs and hashed page tables matter to operating-system code. Early homebrew generally uses direct effective aliases, so this implementation starts with validated direct mappings and treats other access as a fault.

### Memory / MMIO
Wii has 24 MiB MEM1 and 64 MiB MEM2. Common cached aliases are `0x80000000` (MEM1) and `0x90000000` (MEM2), with uncached aliases at `0xC0000000` and `0xD0000000`. Hardware registers occupy `0xCC00xxxx`/`0xCD00xxxx`; exact access widths matter. Broadway accesses memory big-endian. The GX FIFO gather pipe is at `0xCC008000`.

### Hollywood and GX
Hollywood combines the Flipper-compatible graphics core with Wii I/O/security functions. GX command bytes include NOP (`00`), CP register load (`08`), XF load (`10`), indexed XF forms, BP load (`61`), and primitive opcodes in the high range. CP vertex descriptors/VAT describe direct or indexed position, normal, color and texcoord attributes. XF transforms/light state; BP controls rasterization, textures, TEV, blending and EFB copies.

TEV is a programmable fixed-function color/alpha combiner with multiple ordered stages; replacing it with one fixed shader would be incorrect. EFB is embedded render storage; copies produce textures or XFB data. VI scans an XFB and raises timing interrupts. Current code parses CP/XF/BP loads and derives direct attribute widths from VCD/VAT state. It rasterizes points, line families, quads, and triangle families. Indexed array fetch, clipping, projection/viewport state, depth, textures, blending, and TEV remain incomplete, so it does not claim general GX compatibility.

### Devices and timing
PI aggregates interrupts. VI has beam/display timing and interrupt compare registers. AI streams audio; DSP executes audio microcode and communicates by mailbox/interrupt. EXI connects boot ROM/RTC/memory-card-class devices, SI connects controllers, and DI handles optical commands. A deterministic cycle-event queue is preferable to once-per-host-frame updates; the initial VI period is approximate, explicitly not cycle accurate.

### Starlet, IOS, and IPC
Starlet is an ARM926EJ-S security/I/O processor running IOS. Broadway and Starlet exchange request pointers and control/acknowledgement bits through IPC registers and interrupts. IOS exposes `/dev/*` resources with open/close/read/write/ioctl/ioctlv. Planned HLE must preserve request lifecycle and report unknown operations; it must not return fabricated success.

### Disc and NAND
Wii discs contain partitions, metadata and an FST; title data is encrypted. NAND contains IOS, titles, shared content, tickets, saves and configuration in a console-specific filesystem. Parsing can be implemented without secrets, but decryption/execution must use legal user-supplied dumps. Host writes should live beneath `user/nand`, never the repository.

### Wii Remote / input
Wii Remotes communicate over Bluetooth HID with report modes for buttons, accelerometer, IR and extensions (Nunchuk/Classic Controller). Initial HLE can map keyboard/gamepad/mouse state into reports; real Bluetooth is not required for CPU bring-up.

## Known uncertainties

Public sources sometimes conflate GameCube Flipper/Gekko behavior with Wii Hollywood/Broadway compatibility behavior. Register masks, reset values, cache timing, paired-single edge cases and VI timing must be validated against public test programs or legally owned hardware. Until validated, this emulator labels approximations rather than claiming cycle accuracy.
