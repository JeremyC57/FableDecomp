"""bytecmp.py LEAVES : (trial tree) bytes of each row's own function in $L/fa/<addr>.n.obj against retail; relocation fields left out, count of bytes compared"""
import os,struct,sys
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
raw=lambda c:c.get('data') or c.get('raw')
for l in open(sys.argv[1]):
    a,_,leaf=l.split(); p=os.environ['L']+'/fa/%s.n.obj'%a; D=open(p,'rb').read(); s,y=coff(p); v=[x for x in y.values() if x['name']==leaf and x['sec']>0][0]
    k=v['sec']-1; ns=struct.unpack_from('<H',D,2)[0]; sz,pr=struct.unpack_from('<II',D,20+40*k+16); b=D[pr+v['value']:pr+sz]; r=rd(int(a,16),len(b))
    m=set(q for ra,i,t in s[k]['rel'] for q in range(ra-v['value'],ra-v['value']+4)); w=[q for q in range(len(b)) if q not in m and b[q]!=r[q]]
    print(a,len(b),'bytes,',len([q for q in m if q<len(b)])//4,'relocations,','differ at '+str([hex(q) for q in w[:12]]) if w else 'equal')
