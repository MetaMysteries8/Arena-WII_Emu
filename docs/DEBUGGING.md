# Debugging

Use `./arena-wii-emu debug file.dol`. `step` executes one instruction; `regs` prints CPU state; `mem 80000000 40` dumps bytes (addresses and counts parse as hex/decimal respectively); `continue` runs up to the configured instruction limit. Illegal instructions include PC, full opcode and primary opcode in the error. Loader and bus errors are exceptions with bounds/address details.
