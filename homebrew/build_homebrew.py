#!/usr/bin/env python3
"""Build Arena's original, CC0 synthetic Wii homebrew DOL suite.

No SDK, Nintendo files, external binaries, or cross compiler are required. Every
instruction and GX byte is assembled below so test provenance remains obvious.
"""
from pathlib import Path
import struct
ROOT=Path(__file__).parent
ENTRY=0x80004000

def d(op,rt,ra,imm): return op<<26|rt<<21|ra<<16|(imm&0xffff)
def x(rt,ra,rb,xo,rc=0): return 31<<26|rt<<21|ra<<16|rb<<11|xo<<1|rc
def addi(rt,ra,v): return d(14,rt,ra,v)
def addis(rt,ra,v): return d(15,rt,ra,v)
def ori(ra,rs,v): return d(24,rs,ra,v)
def lwz(rt,ra,v): return d(32,rt,ra,v)
def stw(rs,ra,v): return d(36,rs,ra,v)
def sc(): return 17<<26

def dol(name,ops):
    code=b''.join(struct.pack('>I',o) for o in ops)
    out=bytearray(0x100+len(code))
    for off,val in ((0,0x100),(0x48,ENTRY),(0x90,len(code)),(0xe0,ENTRY)):
        struct.pack_into('>I',out,off,val)
    out[0x100:]=code
    path=ROOT/'bin'/f'{name}.dol';path.parent.mkdir(exist_ok=True)
    path.write_bytes(out);print(f'{path.name}: {len(ops)} instructions')

def load32(reg,value): return [addis(reg,0,value>>16),ori(reg,reg,value)]
def fifo_program(stream):
    stream+=bytes((-len(stream))%4)
    ops=load32(3,0xcc008000)
    for i in range(0,len(stream),4):
        ops+=load32(4,int.from_bytes(stream[i:i+4],'big'))+[stw(4,3,0)]
    return ops+[sc()]

def vertex(x,y,z,color): return struct.pack('>hhhI',x,y,z,color)

# Integer execution: ((37 + 5) * 9) = 378 at the public test mailbox.
ops=[addi(3,0,37),addi(4,0,5),x(5,3,4,266),addi(6,0,9),x(7,5,6,235)]
ops+=load32(8,0x80003000)+[stw(7,8,0),sc()]
dol('cpu_mailbox',ops)

# Write through MEM1 cached alias, read through uncached alias, publish result.
ops=load32(3,0x80002000)+load32(4,0xdecafbad)+[stw(4,3,0)]
ops+=load32(5,0xc0002000)+[lwz(6,5,0)]+load32(7,0x80003000)+[stw(6,7,0),sc()]
dol('memory_alias',ops)

# Real GX CP register loads: VCD0=direct XYZ position + direct color0;
# VAT0=XYZ/S16 and RGBA/RGBA8. Then draw a triangle strip and line strip.
vcd=(1<<9)|(1<<13)
vat=(1)|(3<<1)|(1<<13)|(5<<14)
stream=bytearray([0x08,0x50])+vcd.to_bytes(4,'big')
stream+=bytes([0x08,0x70])+vat.to_bytes(4,'big')
stream+=bytes([0x61,0x4f,0x10,0x20,0xff,0x61,0x50,0x20,0x30,0x00])
stream+=bytes([0x98,0,4])
stream+=vertex(-150,-100,0,0xff4040ff)+vertex(-150,100,0,0x40ff40ff)
stream+=vertex(150,-100,0,0x4040ffff)+vertex(150,100,0,0xffffffff)
stream+=bytes([0xb0,0,5])
for x,y in [(-220,0),(-110,-150),(0,0),(110,-150),(220,0)]: stream+=vertex(x,y,0,0xffd040ff)
dol('gx_showcase',fifo_program(bytes(stream)))
