"""pairs.py : relocation names of each row's own function, HEAD object against new object, same offset; prints owner, offset, old, new, retail's address"""
import os,re,struct,sys
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<8sIIII',d,o+40*i) for i in range(n)]
def rd(a,k):
    for _,vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
def fn(p,leaf):
    s,y=coff(p); v=[x for x in y.values() if x['name']==leaf and x['sec']>0][0]; c=s[v['sec']-1]; return {ra-v['value']:(y[i]['name'],t) for ra,i,t in c['rel'] if ra>=v['value']},{x['name']:x['sec'] for x in y.values()}
L=os.environ['L']+'/fa/'
for l in open(sys.argv[1]):
    a,ho,hn=l.split(); H,hs=fn(L+a+'.h.obj',ho); N,ns=fn(L+a+'.n.obj',hn); A=int(a,16); assert sorted(H)==sorted(N),(a,sorted(set(H)^set(N)))
    for k in sorted(H):
        if H[k][0]!=N[k][0] and not H[k][0].startswith('$L'):
            w=struct.unpack('<I',rd(A+k,4))[0]; w=(w+A+k+4)&0xffffffff if H[k][1]==20 else w; print(a,'%03x'%k,H[k][0],N[k][0],'%08x'%w,sep='\t')
    print(a,'names only at HEAD:',sorted(x for x in set(hs)-set(ns) if not x.startswith('$L'))[:12],'only new:',sorted(x for x in set(ns)-set(hs) if not x.startswith('$L'))[:30])
