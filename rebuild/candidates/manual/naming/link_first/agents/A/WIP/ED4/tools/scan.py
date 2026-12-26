"""scan.py OBJ ADDR.. : functions of OBJ byte-equal to retail at each address"""
import sys,os,struct
W,L=os.environ['W'],os.environ['L']; p,ad=sys.argv[1],sys.argv[2:]; sys.argv=['x','y','z']
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
src=open(L+'/tools/dcmp.py').read(); exec(src[src.index("d=open(os.environ['FABLE_EXE']"):src.index('p,c=sys.argv')])
D=open(p,'rb').read(); s,y=coff(p); F=[]
for v in y.values():
    n=v['name']
    if v['sec']<=0 or n.startswith(('.','$','??_C','__real')): continue
    k=v['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16)
    if struct.unpack_from('<I',D,20+40*k+36)[0]&0x20 and sz: F.append((n,D[pr:pr+sz],{q for ra,i,t in s[k]['rel'] for q in range(ra,ra+4)}))
for a in ad:
    g=[(len(b),n) for n,b,m in F if (lambda R:all(i in m or b[i]==R[i] for i in range(len(b))))(rd(int(a,16),len(b)))]
    print(a,*['%d %s'%x for x in sorted(g,reverse=True)[:3]] or ['NONE'])
