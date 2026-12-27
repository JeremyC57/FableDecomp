# al_pdb.py KIT: new own names against the three PDB sets
import re,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'; K=sys.argv[1]
N=dict(l.strip().split('=',1) for l in open(L+f'in/{K}/names.txt') if '=' in l); P={}
for i,f in enumerate(('egor_pdb_names','fablewin_pdb_names','egod_carved_names')):
    for l in open(f'ghidra_out/{f}.tsv',errors='replace'):
        m=re.search(r'\t(\?\S+)',l)
        if m: P.setdefault(m[1],set()).add('RFD'[i])
def key(n):
    # member of a template class or plain: text up to the closing of the class part / the function template name
    m=re.match(r'\?\?\$(\w+)@',n)
    if m: return '??$'+m[1]+'@'
    m=re.match(r'(\?\??\w+@?\?\$\w+@)',n)
    if m: return m[1]
    return '@@'.join(n.split('@@')[:1])
T={}
for p in P: T.setdefault(key(p),[]).append(p)
import difflib
ok=0
for r,n in sorted(N.items()):
    if n in P: ok+=1; continue
    c=T.get(key(n),[]); a=re.findall(r'[VUW4]*([A-Z]\w{4,})@',n)
    c=sorted(c,key=lambda x:-difflib.SequenceMatcher(None,x[:500],n[:500]).quick_ratio())[:40]
    c=sorted(c,key=lambda x:-difflib.SequenceMatcher(None,x,n,autojunk=False).ratio())[:1]
    q=difflib.SequenceMatcher(None,c[0],n,autojunk=False).ratio() if c else 0
    if q>0.6: print(r,'%.2f'%q,'\n   new',n,'\n   pdb',c[0],''.join(sorted(P[c[0]])))
    else: print(r,'none',n[:200])
print('in a PDB',ok,'of',len(N))
