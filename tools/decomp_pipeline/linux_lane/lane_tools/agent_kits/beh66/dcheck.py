# dcheck.py <SLOT_TABLE_CHANGES> <rec.json> <out_ok> <out_skipped>: derived slot add lines screened: ??_E / ?v00@ skipped (not landed);
# kept only when the symbol is the target's self in the simulated record (self_leaf) or, for an untracked/unlanded target, in a PDB name set;
# and the symbol binds no other target in reloc_bindings / self_symbols (no multi-target).
import sys,json,os
W=os.environ['W']; src,recp,ok,sk=sys.argv[1:5]; rec=json.load(open(recp))
pdb=set()
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    for l in open(f'{W}/ghidra_out/{f}',errors='replace'):
        p=l.rstrip('\n').split('\t')
        if len(p)>1: pdb.add(p[1])
tg={}
for l in open(f'{W}/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]:
    f=l.split('\t'); tg.setdefault(f[0],set()).add(f[1])
for l in open(f'{W}/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    f=l.split('\t'); tg.setdefault(f[1],set()).add(f[0])
L=open(src).read().splitlines(); o=[L[0]]; s=[L[0]+'\treason']
for l in L[1:]:
    f=l.split('\t'); sym,t=f[1],f[2]; r=rec.get(t,{})
    if sym.startswith('??_E') or '?v00@' in sym: s.append(l+'\tderived ??_E / ?v00@ line: not landed'); continue
    if tg.get(sym,set())-{t}: s.append(l+'\tsymbol already binds '+','.join(tg[sym]-{t})); continue
    if r.get('self_leaf'):
        if r['self_leaf']==sym: o.append(l); continue
        s.append(l+'\ttarget self is '+r['self_leaf']); continue
    if sym in pdb: o.append(l); continue
    s.append(l+'\tunlanded target, symbol in no PDB set')
open(ok,'w').write('\n'.join(o)+'\n'); open(sk,'w').write('\n'.join(s)+'\n'); print(len(o)-1,'kept',len(s)-1,'skipped')
