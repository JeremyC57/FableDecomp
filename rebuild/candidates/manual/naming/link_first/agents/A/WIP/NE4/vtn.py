"""vtn.py TABLE N [NAMES.tsv] : retail class table with the landed name of every slot"""
import os,sys,struct
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
N={l[:8]:l.split('\t')[1]+'  ['+l.split('\t')[3]+']' for l in open(sys.argv[3] if len(sys.argv)>3 else os.environ['L']+'/NAMES_head.tsv')}
t=int(sys.argv[1],16)
for i in range(int(sys.argv[2])): a='%08x'%struct.unpack('<I',rd(t+4*i,4))[0]; print(i,a,N.get(a,'-')[:150])
