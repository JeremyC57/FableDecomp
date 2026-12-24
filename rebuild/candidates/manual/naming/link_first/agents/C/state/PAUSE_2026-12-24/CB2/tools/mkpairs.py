"""mkpairs.py CMPDIR ROW[=NEWNAME]...: HAND pair lines (owner old new retail-target) for own-function relocations whose name changes; data targets are printed with #data"""
import sys,os,struct
a0=sys.argv[2:]; sys.argv=[sys.argv[0],sys.argv[1]]; sys.path.insert(0,os.environ['L']+'/tools')
import cmpcopies as C
P_,_=C.CP.pairs((os.environ.get('HT') or C.W+'_h'),os.environ['CENSUS_CACHE'],ent=C.ent)
lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
x=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',x,60)[0]; n=struct.unpack_from('<H',x,pe+6)[0]; o=pe+24+struct.unpack_from('<H',x,pe+20)[0]
S=[struct.unpack_from('<IIII',x,o+40*i+8) for i in range(n)]
def rd(v,k):
    r=v-0x400000
    for vs,va,rs,rp in S:
        if va<=r<va+max(vs,rs): return x[rp+r-va:rp+r-va+k]
seen=set()
for q in a0:
    a,_,nn=q.partition('='); H,Q=C.sect('%s/%s.head.obj'%(sys.argv[1],a)),C.sect('%s/%s.new.obj'%(sys.argv[1],a)); old=P_[a+'#self']
    f=lambda D,s:[v for k,v in D.items() if k[1].startswith('.text') and lead(k)==C.N(s)][0]
    for p,w in zip(f(H,old)[4],f(Q,nn or old)[4]):
        if p[2]==w[2]: continue
        t=struct.unpack('<i',rd(int(a,16)+p[0],4))[0]; t=int(a,16)+p[0]+4+t if p[1]==0x14 else t&0xffffffff
        l='\t'.join((a,p[2],w[2],'%08x'%t)); 
        if l not in seen: seen.add(l); print(('' if p[1]==0x14 else '#data ')+l)
