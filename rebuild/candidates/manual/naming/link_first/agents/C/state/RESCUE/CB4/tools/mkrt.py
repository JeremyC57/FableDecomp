"""mkrt.py KIT: row table for the README from in/KIT/HAND.tsv: name at HEAD, name now, source of the name; rows without a new own name: the callees that they name anew"""
import sys,re,subprocess,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB4'; K=sys.argv[1]; I=f'{L}/in/{K}/'; G='/home/user/FableDecomp/ghidra_out/'
T=[('Ego_r.pdb','egor_pdb_names.tsv'),('FableWin.pdb','fablewin_pdb_names.tsv'),('Ego_d.pdb','egod_carved_names.tsv')]
AN=lambda s: re.sub(r'\?A0x[0-9a-f]{0,8}@','?A0x@',s)
T=[(n,set(x for l in open(G+f,errors='replace') for x in AN(l.rstrip('\n')).split('\t'))) for n,f in T]
def und(n):
    if not n.startswith('?'): return n
    x=subprocess.run(['llvm-undname','--no-access-specifier','--no-calling-convention','--no-return-type','--no-member-type',n],capture_output=True,text=True).stdout.split('\n')[1]
    x=re.sub(r'\b(class|struct|enum|union) ','',x)
    x=re.sub(r'\b(public|protected|private): ','',x).replace('virtual ','').replace('`scalar deleting dtor\'','deleting destructor')
    x=re.sub(r', std::allocator<(?:[^<>]|<(?:[^<>]|<(?:[^<>]|<[^<>]*>)*>)*>)*>','',x)
    x=x.replace('std::_Nonconst_traits','_Nonconst_traits').replace('std::__false_type const &','__false_type').replace('std::random_access_iterator_tag const &','random_access_iterator_tag')
    return x.strip().replace("`anonymous namespace'",'(anonymous namespace)')
rows=open(I+'rows.txt').read().split(); own={}; cal=collections.defaultdict(list)
for l in open(I+'HAND.tsv').read().splitlines()[1:]:
    r,o,n,t=l.split('\t')
    if r==t: own[r]=(o,n)
    else: cal[r].append((o,n,t))
import os,glob
if os.path.exists(I+'names.txt'):   # own names that HAND.tsv does not have yet (it is written by the build)
    H={l.split('\t')[0]:l.split('\t')[1].strip() for l in open(S+'/wt_cb4_t/rebuild/oracles/self_symbols.tsv') if '\t' in l}
    for l in open(I+'names.txt'):
        if '=' in l:
            r,n=l.strip().split('=',1)
            if r in own: continue
            if H.get(r) is None:   # a home without a line in self_symbols.tsv at HEAD: the name of the landed text's Leaf line
                g=glob.glob(S+f'/wt_cb4_t/rebuild/src/compiled/{r[:2]}/{r[2:4]}/*_{r}.cpp'); m=re.search(r'^//\s*Leaf:\s*(\S+)',open(g[0],errors='replace').read(),re.M) if g else None
                if m: H[r]=m[1]
            if H.get(r)!=n: own[r]=(H.get(r) or 'no name',n)
print('| Row | Name at HEAD | Name now | Source |\n|---|---|---|---|')
for r in rows:
    if r in own:
        o,n=own[r]; c=[a for a,s in T if AN(n) in s]
        print(f"| 0x{r.upper()} | `{und(o)[:110]}` | `{und(n)}` | {' and '.join(c) if c else 'no PDB; see `DESCRIPTIVE.tsv`'} |")
    else:
        print(f"| 0x{r.upper()} | (caller) | own name unchanged; new callee names: {', '.join('0x'+t.split()[0].upper() if t!='?' else '`'+und(n)[:60]+'`' for o,n,t in cal[r]) or 'none'} | |")
