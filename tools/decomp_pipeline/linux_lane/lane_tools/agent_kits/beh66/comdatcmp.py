# comdatcmp.py <ours.obj> <ref.obj> [prefix]: every COMDAT section of ours whose symbol starts with prefix (default all): present in ref?
# bytes + relocations (offset -> symbol name, type) identical? Prints one line per symbol + a summary.
import sys,os,hashlib
sys.path.insert(0,os.environ['W']+'/tools/decomp_pipeline')
import reloc_identity as RI
def load(p):
    secs,syms=RI.coff_read(p,relocation_types=True); d={}
    for i,s in syms.items():
        if s['sec']>0 and s['cls']==2:
            sec=secs[s['sec']-1]
            if not (sec['chars'] & 0x1000): continue   # LNK_COMDAT
            rel=tuple(sorted((o,syms[x]['name'],sec['reloc_types'].get(o)) for o,x in sec['relocs'].items()))
            d.setdefault(s['name'],(sec['data'],rel,s['value']))
    return d
o,r=load(sys.argv[1]),load(sys.argv[2]); pre=sys.argv[3] if len(sys.argv)>3 else ''
n=eq=miss=ne=0
for k in sorted(o):
    if not k.startswith(pre): continue
    n+=1
    if k not in r: miss+=1; print('ONLY_OURS',k); continue
    if o[k]==r[k]: eq+=1; print('IDENTICAL',k,hashlib.sha1(repr(o[k]).encode()).hexdigest()[:12])
    else: ne+=1; print('DIFFER',k,len(o[k][0]),len(r[k][0]))
print(f'SUMMARY {n} comdats prefix={pre!r}: identical {eq} differ {ne} only_ours {miss}')
