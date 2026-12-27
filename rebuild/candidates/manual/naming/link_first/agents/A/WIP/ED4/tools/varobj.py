"""varobj.py ADDR[,ADDR] ROW.. : symbols that the trial object of ROW (function byte-equal with retail) binds at ADDR (absolute relocations)"""
import sys,os,struct
A={int(x,16) for x in sys.argv[1].split(',')}; args=sys.argv[2:]
W=os.environ['W']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
src=open(os.environ['L']+'/tools/dcmp.py').read(); exec(src[src.index("d=open(os.environ['FABLE_EXE']"):src.index('p,c=sys.argv')])
for r in args:
    p=os.environ['L']+'/try/'+r+'.obj'
    if not os.path.exists(p): print(r,'NO OBJECT'); continue
    D=open(p,'rb').read(); s,y=coff(p); f=0; g=set()
    for v in y.values():
        if v['sec']<=0 or v['name'].startswith(('.','$','??_C','__real')): continue
        k=v['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16)
        if not struct.unpack_from('<I',D,20+40*k+36)[0]&0x20 or sz<5: continue
        b=D[pr:pr+sz]; R=rd(int(r,16),sz); m={q for ra,i,t in s[k]['rel'] for q in range(ra,ra+4)}
        if not all(q in m or b[q]==R[q] for q in range(sz)): continue
        f=1
        for ra,i,t in s[k]['rel']:
            if t==6:
                x=(struct.unpack_from('<I',R,ra)[0]-struct.unpack_from('<I',b,ra)[0])&0xffffffff
                if x in A: g.add('%08x=%s'%(x,y[i]['name'] if i in y else i))
    print(r,'' if f else 'NOT EQUAL',' '.join(sorted(g)) or '-')
