# classcheck.py <gNN> : for every `replace` line of the group's DESCRIPTIVE.tsv (a descriptive name replaced by another), the class
# tokens that differ between the registry's spelling and the new one, and where the old class is still named after the group lands:
# table lines / self lines the group does not change, and landed sources outside the group. -> <G>/CLASSCHECK.md (appended to the README)
import os,sys,re,subprocess,collections
S=os.environ['S']; R='/home/user/FableDecomp'; g=sys.argv[1]; G=f'{S}/naming/{g}'
rows=set(l.split('\t')[0] for l in open(G+'/units.tsv').read().splitlines() if l.strip())
reg={}
for l in open(R+'/rebuild/oracles/descriptive_names.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>1: reg[q[0]]=q
rep=[l.split('\t') for l in open(G+'/DESCRIPTIVE.tsv').read().splitlines()[1:] if l.startswith('replace\t')]
def classes(sym): return set(re.findall(r'(?<=[@V U])(C[A-Z]\w+)(?=@)',' '+sym.replace('?',' ? ')))|set(re.findall(r'@(C[A-Z]\w+)@@',sym))|set(re.findall(r'[VU](C[A-Z]\w+)@@',sym))
tc=[l.split('\t') for l in open(G+'/TABLE_CHANGES.tsv').read().splitlines()[1:]]
gone=set((x[1],x[2]) for x in tc if x[0]=='delete')
tab=[l.split('\t') for l in open(R+'/rebuild/oracles/reloc_bindings.tsv').read().splitlines()[1:]]
tab=[x for x in tab if len(x)>=3 and (x[0],x[1]) not in gone]
newself={l.split('\t')[0] for l in open(G+'/SELF_SYMBOLS.tsv').read().splitlines() if l.strip()}
selfs={}
for l in open(R+'/rebuild/oracles/self_symbols.tsv').read().splitlines()[1:]:
    q=l.split('\t')
    if len(q)>1: selfs[q[0]]=q[1]
out=['## Descriptive names replaced by other descriptive names (`DESCRIPTIVE.tsv` replace lines)','',
     'One address, one registry line: each of these addresses already has a best-guess name in `descriptive_names.tsv`; the group replaces it.',
     'Per line: the registry spelling, the new spelling with Codex\'s basis and note, the class tokens that change, and where the old class is',
     'still named after this group (table / self lines the group does not touch, landed sources outside the group).','']
for q in rep:
    a,new=q[1],q[2]; old=reg.get(a,['','?'])[1]
    oc,nc=classes(old)-classes(new),classes(new)-classes(old)
    out.append(f'- **0x{a.upper()}**: `{old}` -> `{new}` ({q[3]}). {q[4][:400]}')
    for c in sorted(oc):
        t=[x for x in tab if c in classes(x[0])]; s=[k for k,v in selfs.items() if c in classes(v) and k not in newself]
        r=subprocess.run(['grep','-rlw',c,R+'/rebuild/src/compiled','--include=*.cpp'],capture_output=True,text=True).stdout.split()
        outside=sorted(set(m.group(1) for f in r for m in [re.search(r'_([0-9a-f]{8})\.cpp$',f)] if m and m.group(1) not in rows))
        out.append(f'  - old class `{c}` (new: {", ".join("`"+x+"`" for x in sorted(nc)) or "same class, other member"}): after the group {len(t)} table lines, {len(s)} self lines and {len(outside)} landed sources outside the group still name it'
                   + (': ' + ', '.join('0x'+x.upper() for x in (sorted(set(x[1] for x in t))+s+outside)[:12]) if (t or s or outside) else ' (none: the class name moves as a whole)'))
    if not oc: out.append('  - same class; only the member name or signature changes')
open(G+'/CLASSCHECK.md','w').write('\n'.join(out)+'\n'); print(len(rep),'replace lines'); print('\n'.join(out[6:])[:1800])
