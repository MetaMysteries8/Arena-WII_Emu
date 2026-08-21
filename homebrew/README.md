# Bundled synthetic Wii homebrew

These tiny programs are original CC0 test homebrew. Their complete machine-code generators are in `build_homebrew.py`; they use no Nintendo SDK, firmware, copyrighted assets, or external emulator core. Prebuilt DOLs are included so users can run them without a PowerPC toolchain.

- **cpu_mailbox.dol** executes integer arithmetic and multiplication and writes `378` to `0x80003000`.
- **memory_alias.dol** writes `0xDECAFBAD` through MEM1's cached alias, reads it through the uncached alias, and publishes the result at `0x80003000`.
- **gx_showcase.dol** configures real GX VCD/VAT CP registers, then emits a four-vertex triangle strip and five-vertex line strip through the gather pipe.

Rebuild and run:

```sh
python3 homebrew/build_homebrew.py
./arena-wii-emu run --headless homebrew/bin/cpu_mailbox.dol
./arena-wii-emu run --headless homebrew/bin/memory_alias.dol
./arena-wii-emu run --headless --frame showcase.ppm homebrew/bin/gx_showcase.dol
```

To inspect mailbox results, use debugger command `mem 80003000 4` after `continue`.
