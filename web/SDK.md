# Arena Wii Web SDK

The browser port is a zero-dependency ES module. It runs locally in the browser and does not upload executable or NAND data.

```js
import { WiiWebEmulator } from './core.js';

const bytes = new Uint8Array(await file.arrayBuffer());
const emulator = new WiiWebEmulator();
const loadInfo = emulator.loadDol(bytes);
const result = emulator.run(1_000_000);
emulator.present(document.querySelector('canvas'));
console.log(result.pc, result.mailbox, result.gx);
```

## Public API

- `new WiiWebEmulator()` creates isolated MEM1, MEM2, Broadway, and GX state.
- `loadDol(Uint8Array|ArrayBuffer)` validates and loads DOL sections/BSS, then resets Broadway to the entry point.
- `run(maxInstructions)` executes synchronously and returns CPU, mailbox, and GX statistics.
- `status()` returns the current observable state without advancing emulation.
- `present(canvas)` copies the software EFB to a 640×480 HTML canvas.

Lower-level `Memory`, `Broadway`, `GX`, `loadDol`, and `EmulationError` exports are available for tests and tools. Unsupported instructions and GX formats throw explicit errors.

## Development

```sh
cd web
npm test
npm run serve
# open http://localhost:8080/web/
```

No package installation or build step is needed. The web core intentionally starts small rather than shipping a multi-megabyte framework. The native C++ core remains more complete; a future WebAssembly build can implement this same API after the platform has broader compatibility.

## Wii Menu input model

The intended legal input is a user-owned NAND directory, not a bundled Menu WAD. The website currently scans selected local paths for the System Menu title (`00000001/00000002`) and ticket without reading or uploading secrets. Actual boot is blocked on IOS/IPC, NAND title/content handling, Broadway MMU/exceptions, and substantially broader GX. Import detection is preparation, not a compatibility claim.
