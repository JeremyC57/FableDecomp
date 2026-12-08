# callers.py <hexaddr>...: retail E8/E9 rel32 sites that target each address (text section scan)
import struct,sys,os
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack('<I',d[0x3c:0x40])[0]; n=struct.unpack('<H',d[pe+6:pe+8])[0]; so=pe+24+struct.unpack('<H',d[pe+20:pe+22])[0]
for i in range(n):
  s=d[so+40*i:so+40*i+40]
  if s[:5]==b'.text': va=struct.unpack('<I',s[12:16])[0]+0x400000; raw=struct.unpack('<I',s[20:24])[0]; sz=struct.unpack('<I',s[16:20])[0]
T=[int(a,16) for a in sys.argv[1:]]
for o in range(raw,raw+sz-5):
  if d[o] in (0xE8,0xE9):
    t=(va+(o-raw)+5+struct.unpack('<i',d[o+1:o+5])[0])&0xffffffff
    if t in T: print(hex(t),hex(va+o-raw),'call' if d[o]==0xE8 else 'jmp')
