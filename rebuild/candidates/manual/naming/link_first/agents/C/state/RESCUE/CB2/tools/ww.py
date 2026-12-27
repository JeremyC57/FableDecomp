"""ww.py KIT : wrong-way check: pairs (owner old new target) and own renames where the OLD name stands in a PDB name set and the new one does not (the reader took the home's landed name although the caller was right)"""
import sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/'; K=sys.argv[1]; G='/tmp/claude-0/s/912842151751/scratchpad/wt_cb2_g/'
P=set()
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    for l in open(G+'ghidra_out/'+f,errors='replace'): P.update(l.rstrip('\n').split('\t')[:2])
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import pdbraw   # the raw files: ghidra_out's lists leave publics out, and egod_carved_names.tsv holds only names that stand in neither of the other two (2026-12-27)
for _n in pdbraw.N: P.update(pdbraw.pub(_n))
S={q[0]:q[1] for q in (l.rstrip('\n').split('\t') for l in open(G+'rebuild/oracles/self_symbols.tsv',errors='replace')) if len(q)>1}
n=0; no=0
for l in open(L+K+'/pairs.tsv'):
    o,a,b,t=l.rstrip('\n').split('\t')[:4]
    if a in P and b not in P: print('WRONG WAY',o,'target',t,a,'->',b); n+=1
    elif b not in P and '@std@@' not in b and not b.startswith('??$') and b[:1]=='?': no+=1; print('no PDB name:',o,t,a[:90],'->',b[:120])
for l in open(L+K+'/ren.txt'):
    a,b=l.rstrip('\n').split('=',1)
    if S.get(a) in P and b not in P: print('WRONG WAY own',a,S[a],'->',b); n+=1
print('WW',K,'wrong way',n,'new names without PDB',no)
