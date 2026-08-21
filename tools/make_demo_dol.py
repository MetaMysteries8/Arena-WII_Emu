#!/usr/bin/env python3
"""Create a freely redistributable synthetic Broadway DOL which sends a GX triangle."""
import struct, pathlib
entry=0x80004000
# BP clear followed by GX triangles command and 3 direct POS s16/CLR RGBA8 vertices.
stream=bytes.fromhex(
 '61 4f 10 20 30' '90 00 03'
 'ff9c ffb0 0000 0000 ff0000ff'
 '0064 ffb0 0000 0000 00ff00ff'
 '0000 0064 0000 0000 0000ffff')
assert len(stream)==44
ops=[]
def addis(rd,ra,imm): return (15<<26)|(rd<<21)|(ra<<16)|(imm&0xffff)
def ori(ra,rs,imm): return (24<<26)|(rs<<21)|(ra<<16)|(imm&0xffff)
def stw(rs,ra,d): return (36<<26)|(rs<<21)|(ra<<16)|(d&0xffff)
ops += [addis(3,0,0xcc00), ori(3,3,0x8000)]
for i in range(0,len(stream),4):
    word=int.from_bytes(stream[i:i+4],'big')
    ops += [addis(4,0,word>>16), ori(4,4,word), stw(4,3,0)]
ops += [17<<26]
code=b''.join(struct.pack('>I',x) for x in ops)
out=bytearray(0x100+len(code))
def put(off,v): struct.pack_into('>I',out,off,v)
put(0x00,0x100);put(0x48,entry);put(0x90,len(code));put(0xe0,entry)
out[0x100:]=code
path=pathlib.Path(__file__).parent/'demo_triangle.dol';path.write_bytes(out)
print(f'wrote {path}: {len(code)//4} PPC instructions, {len(stream)} GX bytes')
