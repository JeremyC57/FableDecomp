#!/usr/bin/env python3
"""things.py <pid> retail|build2 <out>: every thing of the running game's world: class table (as retail address where the map has it), type, player, def index, position"""
import os,sys,struct,re
S=os.environ['S'];pid,which,out=sys.argv[1:4]
m=open('/proc/%s/mem'%pid,'rb',0)
def rd(a,n): m.seek(a); return m.read(n)
def u(a): return struct.unpack('<I',rd(a,4))[0]
r=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read()
G=0x13b86a0
if which!='retail':
    # the field that holds the address of PMainGameComponent, taken from the row 0x0058AF10 (first use in retail)
    rows={l.split('\t')[0]:l.split('\t')[1] for l in open(S+'/lanes/LK2/exe_full/check/rows.tsv')}; o=0x18af10; 
    pe=struct.unpack_from('<I',r,0x3c)[0]; n=struct.unpack_from('<H',r,pe+6)[0]; so=pe+24+struct.unpack_from('<H',r,pe+20)[0]
    for i in range(n):
        vs,v,rs,po=struct.unpack_from('<IIII',r,so+40*i+8)
        if v<=o<v+rs: c=r[po+o-v:po+o-v+13000]
    k=c.index(struct.pack('<I',G)); G=u(int(rows['0058af10'],16)+k)
comp=u(G); world=u(comp+0x24); tm=u(world+0x50); head=u(tm+0x18); it=u(head); L=[]
while it!=head and len(L)<200000:
    t=u(it+8); b=rd(t,0x94); L.append((t,b)); it=u(it)
print('component %08x world %08x things %d'%(comp,world,len(L)))
import pickle; pickle.dump(L,open(out,'wb'))
