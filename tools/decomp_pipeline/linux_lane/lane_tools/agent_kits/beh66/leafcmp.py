# leafcmp.py <head lvw root> <new lvw root> <RESULTS.tsv>: per row, HEAD leaf (old self) v new leaf (new self): raw section bytes, relocation
# offsets, and the changed relocation symbol names; .drectve equal. Leaf = the COMDAT/.text section that defines the self symbol.
import sys,os,glob,re
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline')
import reloc_identity as RI
hr,nr,res=sys.argv[1:4]
def leaf(p,sym):
    secs,syms=RI.coff_read(p)
    s=[v for v in syms.values() if v['name']==sym and v['sec']>0]
    if not s: return None,None,None
    sec=secs[s[0]['sec']-1]
    rel=sorted((o,syms[i]['name']) for o,i in sec['relocs'].items())
    dr=b''.join(x['data'] for x in secs if x['name']=='.drectve')
    return sec['data'],rel,dr
for l in open(res).read().splitlines()[1:]:
    a,v,old,new=l.split('\t')[:4]
    h=glob.glob(f'{hr}/**/{a}/{a}.obj',recursive=True); n=glob.glob(f'{nr}/**/{a}/{a}.obj',recursive=True)
    if not h or not n: print(a,'NOOBJ',bool(h),bool(n)); continue
    hd,hrl,hdr=leaf(h[0],old); nd,nrl,ndr=leaf(n[0],new)
    if hd is None or nd is None: print(a,'NOLEAF',hd is None,nd is None); continue
    same_off=[o for o,_ in hrl]==[o for o,_ in nrl]
    ch=[(x[1],y[1]) for x,y in zip(hrl,nrl) if x[1]!=y[1]] if same_off else []
    print(a,'bytes',('EQUAL %d/%d'%(len(nd),len(hd))) if hd==nd else 'DIFF','reloc_offsets',('SAME' if same_off else 'DIFF'),'drectve',('EQUAL' if hdr==ndr else 'DIFF'),'renamed:',sorted(set(ch))[:6],sep=' ')
