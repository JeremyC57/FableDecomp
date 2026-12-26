"""own2.py ROW.. : the leaf of $L/try/ROW.obj = the defined function that is byte-equal with retail at ROW (relocations left out); prints name"""
import sys,os,re,struct
args=sys.argv[1:]; sys.argv=['x','y','z']
W=os.environ['W']; sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
src=open(os.environ['L']+'/tools/dcmp.py').read(); exec(src[src.index("d=open(os.environ['FABLE_EXE']"):src.index('p,c=sys.argv')])
for r in args:
    p=os.environ['L']+'/try/'+r+'.obj'; D=open(p,'rb').read(); s,y=coff(p); g=[]
    for v in y.values():
        n=v['name']
        if v['sec']<=0 or n.startswith(('.','$','??_C','__real')): continue
        k=v['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16)
        if not struct.unpack_from('<I',D,20+40*k+36)[0]&0x20 or sz<5: continue
        b=D[pr:pr+sz]; R=rd(int(r,16),sz); m={q for ra,i,t in s[k]['rel'] for q in range(ra,ra+4)}
        if all(q in m or b[q]==R[q] for q in range(sz)): g.append((sz,n))
    print(r,'EQUAL' if g else 'NONE',*['%d %s'%x for x in sorted(g,reverse=True)[:2]])
