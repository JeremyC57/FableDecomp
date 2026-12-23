"""dcmp.py OBJ SYMBOL ADDR ... : bytes of SYMBOL in OBJ against retail at each ADDR, relocation fields left out, and what the relocations name"""
import os,struct,sys
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]; S=[struct.unpack_from('<IIII',d,o+40*i+8) for i in range(n)]
def rd(a,k):
    for vs,va,rs,rp in S:
        if va+0x400000<=a<va+0x400000+max(vs,rs): return d[rp+a-0x400000-va:rp+a-0x400000-va+k]
p,c=sys.argv[1:3]; D=open(p,'rb').read(); s,y=coff(p); v=[x for x in y.values() if x['name']==c and x['sec']>0]
if not v: sys.exit(c+' not emitted')
k=v[0]['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16); b=D[pr:pr+sz]; m={q for ra,i,t in s[k]['rel'] for q in range(ra,ra+4)}
for a in sys.argv[3:]:
    r=rd(int(a,16),len(b)); w=[q for q in range(len(b)) if q not in m and b[q]!=r[q]]; print(c,a,len(b),'bytes','EQUAL' if not w else 'differs from +%x'%w[0])
    print('   ',[(hex(ra),y[i]['name'][:50],'%08x'%((struct.unpack('<I',r[ra:ra+4])[0]+(int(a,16)+ra+4 if t==20 else 0))&0xffffffff)) for ra,i,t in s[k]['rel'] if 'except_list' not in y[i]['name']])
