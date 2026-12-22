#!/usr/bin/env python3
"""locations.py LIST OUT [--rebind] : every place a rename or home change touches, from tables only (nothing is compiled, nothing in a repository is written).
LIST  one line per home: home <tab> proposed name ('-' = keep the self) <tab> core rows (space or comma separated, may be empty) [<tab> group]; '#' lines and a header 'home...' are skipped.
      Several homes may share a group. A core row whose own name changes gets its own line.
OUT   the table; OUT.summary holds one line per address.
Columns: group role address where what current new note. Roles:
  HOME / EDIT      the home / a core row: source file, self unchanged or CHANGES, flags
  BINDER_RESPELL   a landed row that calls the address under another spelling ('in core rows' or 'OUTSIDE core rows'); the note says whether the row DEFINES its own copy under that name or only refers to it
  BINDER_RIGHT     the rows that already use the new name (one line)
  REF_ONLY         rows the object index shows with one of the names, but the binder index does not tie to this address: look before editing
  DEFINER          rows whose object emits a function under the new, old or a stand-in name (the index does not say strong or pick-any, nor whether the copy is equal)
  TABLE            self_symbols, catalog, manifest, label, reloc_bindings and other oracle lines
  HEADER           rebuild/include lines that name the address
Reads sr/loc/defs.tsv, sr/loc/refs.tsv (locindex.py), sr/loc/bind.tsv and bind.tsv.self (binders at the coordinator worktree's HEAD from the census cache; --rebind or a missing file rebuilds them).
Limit: rows listed in bind.tsv.miss have no binder data; they show up only as REF_ONLY, and not at all under a spelling no table knows.
File-local initialiser names (_$E1 ...) repeat in many objects and are not searched.
Names are compared with the ?A0x hash stripped."""
import collections,glob,os,re,subprocess,sys
S='/opt/fable_lane'; W=S+'/wt_coord'; L=S+'/sr/loc'; NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
arg=[a for a in sys.argv[1:] if not a.startswith('--')]
if len(arg)!=2: sys.exit(__doc__)
def rd(p):
    with open(p,encoding='utf-8-sig',errors='replace') as f: return f.read().splitlines()
if '--rebind' in sys.argv or not os.path.exists(L+'/bind.tsv'):
    t=f'{L}/bind.tmp{os.getpid()}'
    subprocess.run(['nice','-n','15',sys.executable,'-B',S+'/sr/bind_index.py',W,S+'/census/cache',t],check=True)
    for x in ('.self','.miss',''): os.replace(t+x,L+'/bind.tsv'+x)
HOMES=[]; CORE=collections.OrderedDict(); prop={}
for l in rd(arg[0]):
    f=l.split('\t')+['']*4
    if not re.fullmatch(r'[0-9a-fA-F]{8}',f[0].strip()): continue
    h=f[0].strip().lower(); g=f[3].strip() or 'home_'+h; HOMES.append((g,h))
    if f[1].strip().startswith(('?','_','@')): prop[h]=f[1].strip()
    c=CORE.setdefault(g,[])
    for a in re.findall(r'[0-9a-f]{8}',f[2].lower()):
        if a not in c: c.append(a)
if not HOMES: sys.exit('no home in '+arg[0])
A=set(h for _,h in HOMES)|{a for c in CORE.values() for a in c}
self_={}; HAS=set()
for l in rd(W+'/rebuild/oracles/self_symbols.tsv'):
    f=l.split('\t')
    if len(f)>1: HAS.add(f[0]); self_[f[0]]=f[1]
for l in rd(L+'/bind.tsv.self'):
    a,_,s=l.partition('\t')
    if a in A and s[:1] in ('?','_','@') : self_.setdefault(a,s)
ent={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",open(W+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(),re.S):
    k=dict(re.findall(r"(\w+) = '([^']*)'",b))
    if 'Address' in k: ent[k['Address'].lower()]=k
man={l.split('\t')[0]:l.split('\t')[1:3] for l in rd(W+'/rebuild/manifest/functions.tsv')}
bind=collections.defaultdict(list); targets=collections.defaultdict(set)
for l in rd(L+'/bind.tsv'):
    f=l.split('\t')
    if len(f)==3: targets[NA(f[0])].add(f[1]); bind[f[1]].append((f[0],f[2].split(','))) if f[1] in A else None
old=lambda a: self_.get(a,'-'); new=lambda a: prop.get(a,old(a))
rb=collections.defaultdict(list)
for l in rd(W+'/rebuild/oracles/reloc_bindings.tsv'):
    f=l.split('\t')
    if len(f)>1 and f[1] in A: rb[f[1]].append((f[0],f[2] if len(f)>2 else ''))
names={a:{NA(s) for s in [old(a),new(a)]+[s for s,_ in bind.get(a,())]+[s for s,_ in rb.get(a,())] if s!='-' and not re.match(r'_\$E\d+$',s)} for a in A}; want=set().union(*names.values())
idx={}
for k in ('defs','refs'):
    idx[k]={}
    for l in rd(f'{L}/{k}.tsv'):
        s,_,r=l.partition('\t')
        if s in want: idx[k][s]=r.split()
tab=collections.defaultdict(list); hexa=re.compile(r'(?<![0-9a-f])[0-9a-f]{8}(?![0-9a-f])')
for p in sorted(glob.glob(W+'/ghidra_out/labels_*.tsv')):
    for l in rd(p):
        f=l.split('\t'); a=f[0].lower().replace('0x','')
        if a in A: tab[a].append(('label','ghidra_out/'+os.path.basename(p),f[1] if len(f)>1 else ''))
for p in ('descriptive_names','reloc_audit','nohome_copies','compiler_local_pairs','reloc_alias_fixes'):
    q=f'{W}/rebuild/oracles/{p}.tsv'
    for l in rd(q) if os.path.exists(q) else ():
        for a in dict.fromkeys(hexa.findall(l.lower())):
            if a in A and (p!='reloc_audit' or l.lower().startswith(a)): tab[a].append(('oracle line',f'rebuild/oracles/{p}.tsv',l.replace('\t',' | ')[:220]))
hdr=collections.defaultdict(list); rx=re.compile(r'0x([0-9A-Fa-f]{8})(?![0-9A-Fa-f])|(?<![0-9A-Fa-fx_])(00[0-9A-Fa-f]{6}|01[0-9A-Fa-f]{6})(?![0-9A-Fa-f])')
for r,_,F in os.walk(W+'/rebuild/include'):
    for n in F:
        if n.endswith(('.h','.inl','.hpp')):
            for i,l in enumerate(rd(os.path.join(r,n)),1):
                for m in rx.finditer(l):
                    a=(m[1] or m[2]).lower()
                    if a in A: hdr[a].append((os.path.relpath(os.path.join(r,n),W)+f':{i}',l.strip()[:200]))
O=[]; SUM=[]
out=lambda *x: O.append('\t'.join(str(i).replace('\t',' ') for i in x))
src=lambda a: 'rebuild/src/compiled/'+ent[a]['Source'] if a in ent else 'NOT LANDED'
def how(r,ss):   # does the caller carry its own copy of the callee, or only refer to it?
    if any(r in idx['defs'].get(NA(s),()) for s in ss): return 'DEFINES its own copy'
    if any(r in idx['refs'].get(NA(s),()) for s in ss): return 'only refers to it'
    return 'not in the object index under this name: look at the source'
for g in CORE:
    H=[h for q,h in HOMES if q==g]; core=CORE[g]
    for a in dict.fromkeys(H+core):
        o,n=old(a),new(a); chg=NA(o)!=NA(n); role='HOME' if a in H else 'EDIT'; e=ent.get(a,{})
        out(g,role,a,src(a),'self CHANGES' if chg else 'self same',o,n,('core row; ' if a in core and role=='HOME' else '')+(e.get('CompilerFlags') or 'default flags'))
        if chg: out(g,'TABLE',a,'rebuild/oracles/self_symbols.tsv','self line' if a in HAS else 'no self line now',o,n,'')
        m=man.get(a,['-','-']); out(g,'TABLE',a,'rebuild/build_candidates.ps1 + rebuild/manifest/functions.tsv','module / name',f"{e.get('Module','-')} / {m[1]}::{m[0]}",n if chg else 'keep','check the label against the new self' if chg else '')
        for k,p,x in dict.fromkeys(tab[a]): out(g,'TABLE',a,p,k,x,'respell or drop' if chg else 'keep','')
        for s,r in rb[a]:
            if NA(s)!=NA(n): out(g,'TABLE',a,'rebuild/oracles/reloc_bindings.tsv','goes when its last binder is respelt',s,n,'line names row '+r)
        for w,x in dict.fromkeys(hdr[a]): out(g,'HEADER',a,w,'names the address',x,n if chg else 'keep','')
        wrong=collections.OrderedDict(); right=set(); seen=set()
        for s,rows in bind.get(a,()):
            seen|=set(rows)
            if NA(s)==NA(n): right|=set(rows); continue
            for r in rows: wrong.setdefault(r,[]).append(s)
        if right: out(g,'BINDER_RIGHT',a,' '.join(sorted(right)),f'{len(right)} rows',n,n,'no edit')
        for r in sorted(wrong): out(g,'BINDER_RESPELL',a,r,'in core rows' if r in core or r in H else 'OUTSIDE core rows',' ; '.join(wrong[r]),n,how(r,wrong[r])+'; '+src(r))
        ndef=0
        for s in sorted(names[a]):
            amb=len(targets[s]-{a}); x=[r for r in idx['refs'].get(s,()) if r not in seen]
            if x: out(g,'REF_ONLY',a,' '.join(x),f'{len(x)} rows',s,n,f'the spelling also binds {amb} other address(es)' if amb else 'binder index older or newer than the object index?')
            d=idx['defs'].get(s,()); ndef+=len(d)
            if d: out(g,'DEFINER',a,' '.join(d),f"{len(d)} rows, "+('new name' if s==NA(n) else 'old self' if s==NA(o) else 'stand-in spelling'),s,n,f'the spelling also binds {amb} other address(es): some copies may be of another function' if amb else '')
        SUM.append('%-24s %s %s %-12s right %3d  definers %3d  respell: %s'%(g,role,a,'self CHANGES' if chg else 'self same',len(right),ndef,' '.join(r+('' if r in core or r in H else '*') for r in sorted(wrong)) or '-'))
open(arg[1],'w').write('group\trole\taddress\twhere\twhat\tcurrent\tnew\tnote\n'+'\n'.join(O)+'\n')
open(arg[1]+'.summary','w').write("(* = outside the core rows)\n"+'\n'.join(SUM)+'\n')
miss=set(rd(L+'/bind.tsv.miss')); mc=sorted(miss&{a for a in A})
bad=[a for a in A if a not in ent]; print(f'{len(HOMES)} homes, {len(O)} lines -> {arg[1]}; summary {arg[1]}.summary'+(f'; NOT LANDED: {" ".join(sorted(bad))}' if bad else '')+f'\nblind spot: {len(miss)} landed rows have no census entry; their calls appear only as REF_ONLY, under a spelling some table ties to the address'+(f' (among your rows: {" ".join(mc)})' if mc else ''))
