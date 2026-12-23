#!/usr/bin/env python3
"""hero.py <pid> retail|build2 <seconds> <out>: samples world frame and the position of the player's things (player 0) from outside, 20 times a second"""
import sys,struct,time,os,re
S=os.environ['S']; pid,which=sys.argv[1:3]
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
print(u(F))
