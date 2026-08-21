# Arena Wii Emulator

A clean-room, from-scratch Nintendo Wii research emulator. This is an early functional interpreter, **not** a replacement for a mature emulator. It executes big-endian PowerPC DOL/ELF code, models MEM1/MEM2 and MMIO, schedules VI interrupts, and accepts a tested subset of the real GX FIFO command stream into a software framebuffer.

No Nintendo firmware, keys, games, or code are included or downloaded.

## Build and test

Requires a C++20 compiler. CMake is supported, and the dependency-free Makefile is convenient on minimal systems:

```sh
make -j2
make test -j2
```

Or:

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j2
ctest --test-dir build --output-on-failure
```

## Run the synthetic Broadway + GX demonstration

```sh
python3 tools/make_demo_dol.py
./arena-wii-emu run --headless --max-instructions 1000 \
  --frame triangle.ppm tools/demo_triangle.dol
```

The generator creates a legal synthetic DOL containing 36 actual PowerPC instructions. The emulated program writes a BP command and triangle command to the emulated `0xCC008000` GX gather pipe. The parsed vertices are software-rasterized into `triangle.ppm`; this is not a prerecorded image or host-side demo shortcut.

Run a user-supplied legal homebrew executable:

```sh
./arena-wii-emu run --headless --max-instructions 1000000 app.dol
./arena-wii-emu debug app.elf
```

Debugger commands: `step`, `regs`, `mem ADDRESS LENGTH`, `continue`, `quit`.

## Current limits

Only a useful subset of Broadway instructions and GX is implemented. There is no MMU translation, cache model, IOS/Starlet, DSP/audio, input, texture/TEV, disc decryption, or retail compatibility. Unknown instructions stop with PC/opcode diagnostics rather than silently succeeding. See [compatibility](docs/COMPATIBILITY.md) and [research](docs/RESEARCH.md).
