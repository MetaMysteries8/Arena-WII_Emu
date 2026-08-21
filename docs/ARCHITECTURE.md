# Architecture

`System` owns all components and wires MMIO. `Bus` is the sole RAM/MMIO access path and performs big-endian conversion and bounds checks. `PpcInterpreter` fetches through the bus and keeps all architectural CPU state explicit. Loaders validate ranges before writing segments. `Scheduler` orders same-cycle events by insertion sequence, making tests deterministic. Devices raise typed causes through `InterruptController`.

GX receives bytes only through its FIFO API/MMIO gather pipe. It incrementally parses command boundaries, stores CP/BP/XF state, decodes constrained direct vertices, and rasterizes into a 640×480 software EFB. PPM is presentation/export, not emulation input.

Current direct GX test vertex format is position XYZ as three big-endian s16 values, two padding bytes, then RGBA8. General VCD/VAT decoding is the next graphics expansion.
