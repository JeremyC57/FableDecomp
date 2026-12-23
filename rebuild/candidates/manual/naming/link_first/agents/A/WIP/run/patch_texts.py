#!/usr/bin/env python3
"""patch_texts.py: a test copy of build.exe in which the text fields of the known wrong rows point at the text that retail has (the text must stand in the build already)"""
import struct,sys,os
S=os.environ['S']; b=bytearray(open(S+'/lanes/LK2/exe_second/build.exe','rb').read()); r=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
def secs(d):
    pe=struct.unpack_from('<I',d,0x3c)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
    return [(d[o+40*i:o+40*i+8].rstrip(b'\0').decode(),)+struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
SB,SR=secs(b),secs(r)
def off(s,va):
    for nm,vs,v,rs,po in s:
        if v<=va-0x400000<v+rs: return po+va-0x400000-v
rows={int(l.split('\t')[0],16):int(l.split('\t')[1],16) for l in open(S+'/lanes/LK2/exe_full/check/rows.tsv') if l.split('\t')[0][:2]=='00' and len(l.split('\t'))>1 and len(l.split('\t')[1])==8}
F=[(0x4804de,0x4810eb,0),(0x47eee4,0x47ef11,1),(0x47eee4,0x47efc2,1),(0x9944a0,0x9944ac,0)]
rd=[s for s in SB if s[0]=='.rdata'][0]
for row,use,wide in F:
    w=struct.unpack_from('<I',r,off(SR,use))[0]; o=off(SR,w); e=o
    if wide:
        while r[e:e+2]!=b'\0\0': e+=2
        t=r[o:e+2]
    else: t=r[o:r.index(b'\0',o)+1]
    # a whole text: the byte(s) before it are zero, and it stands on a 4-byte boundary
    p=rd[4]; f=-1
    while True:
        f=b.find(t,(p if f<0 else f+1),rd[4]+rd[3])
        if f<0 or ((f-rd[4])%4==0 and b[f-1]==0 and b[f-2]==0): break
    fo=off(SB,rows[row]+use-row); old=struct.unpack_from('<I',b,fo)[0]; oo=off(SB,old)
    print('%08x in the build at %08x: %r -> %r'%(use,rows[row]+use-row,bytes(b[oo:oo+34]),t),'found' if f>=0 else 'NOT FOUND')
    if f<0: continue
    # the bytes around the field are retail's
    ro=off(SR,use); assert b[fo-3:fo]==r[ro-3:ro] and b[fo+4:fo+7]==r[ro+4:ro+7], 'code differs'
    struct.pack_into('<I',b,fo,0x400000+rd[2]+f-rd[4])
open(sys.argv[1],'wb').write(b)
