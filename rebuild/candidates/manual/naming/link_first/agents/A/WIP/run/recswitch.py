#!/usr/bin/env python3
"""recswitch.py <pid> retail|build2 save|load <windows path>: sets the game's own input recorder switches (GInputFileName and its flag) in a running test game"""
import os,sys,struct
S=os.environ['S'];pid,which,mode,name=sys.argv[1:5]
exe=S+('/dl/game/Fable The Lost Chapters/Fable.exe' if which=='retail' else '/lanes/LK2/exe_second/build.exe'); d=open(exe,'rb').read(); r=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
def secs(d):
    pe=struct.unpack_from('<I',d,0x3c)[0];n=struct.unpack_from('<H',d,pe+6)[0];o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
    return [(d[o+40*i:o+40*i+8].rstrip(b'\0'),)+struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def off(s,va):
    for _,vs,v,rs,po in s:
        if v<=va-0x400000<v+rs: return po+va-0x400000-v
A=[0x13b85f6,0x13b85f5,0x13b865c]
if which!='retail':
    rows={l.split('\t')[0]:l.split('\t')[1] for l in open(S+'/lanes/LK2/exe_full/check/rows.tsv')}; base=int(rows['004189c2'],16); o=off(secs(r),0x4189c2); c=r[o:o+0x250]
    A=[struct.unpack_from('<I',d,off(secs(d),base+c.index(struct.pack('<I',a))))[0] for a in A]
P=0x13b86a4
if which!='retail':
    o=off(secs(r),0x4166e2); c=r[o:o+0x80]; P=struct.unpack_from('<I',d,off(secs(d),int(rows['004166e2'],16)+c.index(struct.pack('<I',P))))[0]
print('present immediately %08x'%P); print('save flag %08x, load flag %08x, name %08x'%tuple(A))
ds=[s for s in secs(d) if s[0]==b'.data'][0]; end=0x400000+ds[2]+ds[1]; at=(end+15)&~15; room=((end+0xfff)&~0xfff)-at; t=name.encode('utf-16-le')+b'\0\0'; assert room>=len(t)+0x20,room
m=open('/proc/%s/mem'%pid,'r+b',0)
def w(a,b): m.seek(a); m.write(b)
def rd(a,n): m.seek(a); return m.read(n)
print('name before',rd(A[2],4).hex(),'flags',rd(A[0],1).hex(),rd(A[1],1).hex(),'slack',rd(at,8).hex())
w(at+0x20,t); w(at,struct.pack('<IIII',at+0x20,at+0x20+len(t)-2,at+0x20+len(t),1000)); w(A[2],struct.pack('<I',at)); w(A[0 if mode=='save' else 1],b'\1'); w(P,b'\1')
