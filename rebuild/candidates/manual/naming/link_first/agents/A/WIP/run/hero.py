#!/usr/bin/env python3
"""hero.py <pid> retail|build2 <seconds> <out>: samples world frame and the position of the player's things (player 0) from outside, 20 times a second"""
import sys,struct,time,os,re
S=os.environ['S']; pid,which,sec,out=sys.argv[1],sys.argv[2],float(sys.argv[3]),sys.argv[4]
G,F=0x13b86a0,0x13b89bc
m=open('/proc/%s/mem'%pid,'rb',0)
def rd(a,n): m.seek(a); return m.read(n)
def u(a): return struct.unpack('<I',rd(a,4))[0]
if which!='retail':
    r=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); rows={l.split('\t')[0]:l.split('\t')[1] for l in open(S+'/lanes/LK2/exe_full/check/rows.tsv')}
    pe=struct.unpack_from('<I',r,0x3c)[0]; n=struct.unpack_from('<H',r,pe+6)[0]; so=pe+24+struct.unpack_from('<H',r,pe+20)[0]
    def body(a,k):
        for i in range(n):
            vs,v,rs,po=struct.unpack_from('<IIII',r,so+40*i+8)
            if v<=a-0x400000<v+rs: return r[po+a-0x400000-v:po+a-0x400000-v+k]
    G=u(int(rows['0058af10'],16)+body(0x58af10,13000).index(struct.pack('<I',G))); F=u(int(rows['0049d870'],16)+1)
f=open(out,'w'); t0=time.time(); last=None; hero=None
while time.time()-t0<sec:
    try:
        fr=u(F)
        if fr!=last:
            last=fr; w=u(u(G)+0x24)
            if hero is None or fr%30==0:
                tm=u(w+0x50); head=u(tm+0x18); it=u(head); H=[]; k=0
                while it!=head and k<5000:
                    th=u(it+8); b=rd(th,0x94); k+=1
                    if struct.unpack_from('<b',b,0x90)[0]==0 and struct.unpack_from('<I',b,0x60)[0]: H.append((th,b[0x10],struct.unpack_from('<H',b,0x8c)[0]))
                    it=u(it)
                hero=H
            for th,ty,de in hero[:3]:
                p=u(th+0x60); x,y,z=struct.unpack('<fff',rd(p+0xc,12)); f.write('%d\t%d\t%d\t%.4f\t%.4f\t%.4f\n'%(fr,ty,de,x,y,z))
    except (OSError,struct.error,ValueError): hero=None
    time.sleep(.02)
