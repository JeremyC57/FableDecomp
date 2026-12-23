"""funclets.py OUT : name pairs of the references in the 6 unwind rows, read from the parents' old and new objects ($L/t3/old, $L/t3)"""
import os,re,struct,sys
W=os.environ['W']; T3=os.environ['L']+'/t3'; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def rd(a,k):
    for _,vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
def ref(obj,a,ln):
    secs,syms=coff(obj); r=rd(a,ln); t=(a+ln+struct.unpack_from('<i',r,ln-4)[0])&0xffffffff; q=set()
    for s in secs:
        if s['name']!='.text$x': continue
        for ra,si,ty in s['rel']:
            if ty==20 and ra-(ln-4)>=0 and s['raw'][ra-ln+4:ra]==r[:ln-4]: q.add(syms[si]['name'])
    return q,t
out=[]
for a,p,ln in (('01214330','00c349c0',8),('01214342','00c34aa0',8),('01214360','00c34b80',8),('01214380','00c34e60',8),('01214388','00c34e60',11),('0121439d','00c34f30',11),('01212840','00c1ff20',8),('012128a0','00c200d0',8),('012128a8','00c200d0',8),('01212680','00c1f550',8),('01212720','00c1f7e0',8),('01212740','00c1f8a0',8),('01212760','00c1f960',8),('012127a0','00c1fb00',8),('012127c0','00c1fbe0',8)):
    (x,t),(y,_)=ref('%s/old/%s.o.obj'%(T3,p),int(a,16),ln),ref('%s/%s.n.obj'%(T3,p),int(a,16),ln); print(a,p,sorted(x),sorted(y),'%08x'%t)
    if len(x)==len(y)==1 and x!=y: out.append((a,x.pop(),y.pop(),'%08x'%t))
open(sys.argv[1],'w').write(''.join('\t'.join(z)+'\n' for z in out))
