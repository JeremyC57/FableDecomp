"""mkhand.py KEEPFOLDER KIT FAMILY ROWSFILE : KIT.tsv, HAND.tsv from the leaf bodies of $L/head/ROW.obj (HEAD) and $L/try/ROW.obj (new): same bytes, names compared at each address field"""
import sys,os,re,struct,collections
KF,k,fam,rf=sys.argv[1:5]; W,L=os.environ['W'],os.environ['L']; rows=open(rf).read().split(); sys.argv=['x','y','z']
sys.path.insert(0,W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
src=open(L+'/tools/dcmp.py').read(); exec(src[src.index("d=open(os.environ['FABLE_EXE']"):src.index('p,c=sys.argv')]); IMG=rd
SS={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'/rebuild/oracles/self_symbols.tsv',errors='replace')}
A=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x0',s)
def leaf(p,r,want=None):
    D=open(p,'rb').read(); s,y=coff(p); g=[]
    for v in y.values():
        n=v['name']
        if v['sec']<=0 or n.startswith(('.','$','??_C','__real')): continue
        q=v['sec']-1; sz,pr=struct.unpack_from('<II',D,20+40*q+16)
        if not struct.unpack_from('<I',D,20+40*q+36)[0]&0x20 or sz<(1 if r=='01228a50' else 5): continue
        b=D[pr:pr+sz]; R=IMG(int(r,16),sz); m={z for ra,i,t in s[q]['rel'] for z in range(ra,ra+4)}
        if all(z in m or b[z]==R[z] for z in range(sz)):
            g.append((n!=SS.get(r),-sz,n,{ra:(y[i]['name'],(struct.unpack('<I',R[ra:ra+4])[0]-struct.unpack('<I',b[ra:ra+4])[0]+(int(r,16)+ra+4 if t==20 else 0))&0xffffffff) for ra,i,t in s[q]['rel']}))
    g.sort(key=lambda x:x[:3]); return g[0] if g else None
H=['owner\told\tnew\ttarget']; K=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']; B=collections.OrderedDict()
for r in rows:
    o,n=leaf(L+'/head/%s.obj'%r,r),leaf(L+'/try/%s.obj'%r,r)
    if not o or not n: print('NO LEAF',r,bool(o),bool(n)); continue
    if A(o[2])!=A(n[2]):
        K.append('\t'.join((r,fam,'self','self','hand_port',n[2],r,'')))
        H.append('\t'.join((r,o[2],n[2],r)))
        if SS.get(r)!=o[2]: print('TABLE SELF',r,SS.get(r),'| HEAD object',o[2])
    if set(o[3])!=set(n[3]): print('RELOCS',r,sorted(set(o[3])^set(n[3]))[:4])
    seen=set()
    for ra in sorted(set(o[3])&set(n[3])):
        (a,x),(b,z)=o[3][ra],n[3][ra]
        if A(a)==A(b) or a.startswith('??_C') and b.startswith('??_C'): continue
        if (a,b) in seen: continue
        seen.add((a,b)); H.append('\t'.join((r,a,b,'%08x'%z))); B.setdefault(('%08x'%z,b),[]).append(r)
        if x!=z: print('ADDR',r,hex(ra),a,hex(x),b,hex(z))
W1={l.split('\t')[0] for l in H[1:]}
for r in rows:
    if r not in W1: K.append('\t'.join((r,fam,'self','self','hand_port',leaf(L+'/try/%s.obj'%r,r)[2],r,''))); print('row without a HAND line, self line added:',r)
for (t,b),v in sorted(B.items()): K.append('\t'.join((t,fam,'binder','binder','hand_port',b,','.join(dict.fromkeys(v)),'')))
open(KF+'/%s.tsv'%k,'w').write('\n'.join(K)+'\n'); open(KF+'/HAND.tsv','w').write('\n'.join(H)+'\n'); print(len(K)-1,'kit lines',len(H)-1,'hand lines',len(rows),'rows')
