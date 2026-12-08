# immrefs.py <hexaddr>...: every 4-byte little-endian occurrence of each address in the PE image (code imm32 / data pointers), with section
import struct,sys,os
d=open(os.environ['FABLE_EXE'],'rb').read()
pe=struct.unpack('<I',d[0x3c:0x40])[0]; n=struct.unpack('<H',d[pe+6:pe+8])[0]; so=pe+24+struct.unpack('<H',d[pe+20:pe+22])[0]
secs=[]
for i in range(n):
  s=d[so+40*i:so+40*i+40]; secs.append((s[:8].rstrip(b'\0').decode(),struct.unpack('<I',s[12:16])[0]+0x400000,struct.unpack('<I',s[20:24])[0],struct.unpack('<I',s[16:20])[0]))
for a in sys.argv[1:]:
  pat=struct.pack('<I',int(a,16)); o=d.find(pat)
  while o>=0:
    for nm,va,raw,sz in secs:
      if raw<=o<raw+sz: print(a,nm,hex(va+o-raw))
    o=d.find(pat,o+1)
