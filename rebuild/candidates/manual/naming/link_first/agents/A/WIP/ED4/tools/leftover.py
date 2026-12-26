"""leftover.py ROWSFILE : names in the leaf of $L/try/ROW.obj that openlist.tsv still lists as the wrong name of their address, with the right one; and own names against the PDB list"""
import sys,os,re,struct
W,L=os.environ['W'],os.environ['L']; rows=open(sys.argv[1]).read().split(); sys.argv=['x','y','z']
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
src=open(L+'/tools/dcmp.py').read(); exec(src[src.index("d=open(os.environ['FABLE_EXE']"):src.index('p,c=sys.argv')])
A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s); O={}
for l in open(L+'/openlist.tsv'):
    q=l.rstrip('\n').split('\t'); O.setdefault((q[0],A(q[3])),(q[1],q[2]))
for r in rows:
    p=L+'/try/'+r+'.obj'; D=open(p,'rb').read(); s,y=coff(p); done=set()
    for v in y.values():
        if v['sec']<=0 or v['name'].startswith(('.','$','??_C','__real')): continue
        k=v['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*k+16)
        if not struct.unpack_from('<I',D,20+40*k+36)[0]&0x20 or sz<5: continue
        b=D[pr:pr+sz]; R=rd(int(r,16),sz); m={q for ra,i,t in s[k]['rel'] for q in range(ra,ra+4)}
        if not all(q in m or b[q]==R[q] for q in range(sz)) or sz<8: continue
        for ra,i,t in s[k]['rel']:
            x=(struct.unpack('<I',R[ra:ra+4])[0]-struct.unpack('<I',b[ra:ra+4])[0]+(int(r,16)+ra+4 if t==20 else 0))&0xffffffff; n=y[i]['name']; g=O.get(('%08x'%x,A(n)))
            if g and (x,n) not in done: done.add((x,n)); print(r,'%08x'%x,g[0],n[:70],'->',g[1][:110])
        break
