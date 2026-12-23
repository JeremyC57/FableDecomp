#!/usr/bin/env python3
"""mktab.py <out> [<build exe> <rows.tsv>]...: fablerec.tab, one line per exe: time stamp, size, addresses. A build's addresses are read from the same places of the same rows as in retail."""
import struct,sys,os,re
S=os.environ['S']; R=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
def secs(d):
    pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
    return [(d[o+40*i:o+40*i+8].rstrip(b'\0'),)+struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(d,va,n):
    for _,vs,v,rs,po in secs(d):
        if v<=va-0x400000<v+rs: return d[po+va-0x400000-v:po+va-0x400000-v+n]
G=[(0x13b86a0,0x58af10,13000),(0x13b89bc,0x49d870,6),(0x13b8388,0x41674a,0x80),(0x13b865c,0x4189c2,0x250),(0x13b85f6,0x4189c2,0x250),(0x13b85f5,0x4189c2,0x250),(0x13b86a4,0x4166e2,0x80),(0x13b8790,0x892270,16)]
def line(d,rows):
    A=[]
    for g,row,n in G:
        c=rd(R,row,n); k=c.index(struct.pack('<I',g)); A.append(g if rows is None else struct.unpack('<I',rd(d,rows[row]+k,4))[0])
    s=[x for x in secs(d) if x[0]==b'.data'][0]; e=0x400000+s[2]+s[1]; at=(e+15)&~15; room=((e+0xfff)&~0xfff)-at; assert room>=0x500,room
    pe=struct.unpack_from('<I',d,0x3c)[0]; return '%08x %d '%(struct.unpack_from('<I',d,pe+8)[0],len(d))+' '.join('%08x'%x for x in A+[at])
o=[line(R,None)]; a=sys.argv[2:]
for x,r in zip(a[::2],a[1::2]):
    w={int(l.split('\t')[0],16):int(l.split('\t')[1],16) for l in open(r) if re.match('[0-9a-f]{8}\t[0-9a-f]{8}\t',l)}; o.append(line(open(x,'rb').read(),w))
open(sys.argv[1],'w').write('\n'.join(o)+'\n'); print('\n'.join(o))
