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

## Run bundled homebrew

Three original, freely redistributable DOL programs and their complete generators are in [`homebrew/`](homebrew/README.md):

```sh
./arena-wii-emu run --headless homebrew/bin/cpu_mailbox.dol
./arena-wii-emu run --headless homebrew/bin/memory_alias.dol
./arena-wii-emu run --headless --frame showcase.ppm homebrew/bin/gx_showcase.dol
```

`gx_showcase.dol` contains 93 real PowerPC instructions. It configures GX VCD/VAT registers and writes triangle-strip and line-strip commands to the emulated `0xCC008000` gather pipe. Parsed vertices are software-rasterized into `showcase.ppm`; this is not a prerecorded image or host-side shortcut. Rebuild all DOLs reproducibly with `python3 homebrew/build_homebrew.py`.

The older minimal triangle generator remains available as `tools/make_demo_dol.py`.

Run a user-supplied legal homebrew executable:

```sh
./arena-wii-emu run --headless --max-instructions 1000000 app.dol
./arena-wii-emu debug app.elf
```

Debugger commands: `step`, `regs`, `mem ADDRESS LENGTH`, `continue`, `quit`.

## Lightweight web port

A dependency-free browser SDK and website are in [`web/`](web/SDK.md). It independently executes the three bundled DOLs in a JavaScript Broadway interpreter, models MEM1 aliases and the GX gather pipe, and presents the software framebuffer to a canvas.

```sh
cd web
npm test
npm run serve
# open http://localhost:8080/web/
```

The page supports local DOL selection and local NAND-directory structure inspection. Files never leave the browser. It does **not** claim Wii Menu boot yet; see the on-page compatibility explanation and roadmap. A ready-to-copy GitHub Pages workflow is provided at `web/pages-workflow.yml`. Copy it to `.github/workflows/pages.yml` and enable Pages with **GitHub Actions** as the source for zero-server deployment.

## Current limits

Only a useful subset of Broadway instructions and GX is implemented. Direct GX positions, normals, colors, and texture coordinates are consumed according to VCD/VAT state, but indexed arrays and most pixel state remain incomplete. There is no MMU translation, cache model, IOS/Starlet, DSP/audio, input, texture/TEV, disc decryption, or retail compatibility. Unknown instructions stop with PC/opcode diagnostics rather than silently succeeding. See [compatibility](docs/COMPATIBILITY.md) and [research](docs/RESEARCH.md).
