#!/usr/bin/env python3
"""pdb_sig_check.py HAND.tsv : names (column new) that no PDB name set has, while a PDB has the same scope::name with another signature. Run in a worktree root."""
import csv,os,re,glob,sys,collections
names=collections.defaultdict(set)
for f in glob.glob('ghidra_out/*pdb_names.tsv')+['ghidra_out/egod_carved_names.tsv']:
    for l in open(f,errors='replace'):
        for t in l.rstrip('\n').split('\t'):
            if t.startswith('?'): names[t].add(os.path.basename(f)[:8])
import sys; sys.path.insert(0,'/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/tools'); import pdbraw   # the raw files: ghidra_out's lists leave publics out, and egod_carved_names.tsv holds only names that stand in neither of the other two (2026-12-27)
for _n in pdbraw.N:
    for t in pdbraw.pub(_n):
        if t.startswith('?'): names[t].add(_n[:8])
def key(m):
    x=re.match(r'\?(\?[0-9A-Z_]|[A-Za-z_]\w*@)((?:[^@]+@)*)@',m); return x.group(0) if x else None
base=collections.defaultdict(set)
for n in names:
    k=key(n)
    if k: base[k].add(n)
seen=set(); bad=0
for r in csv.DictReader(open(sys.argv[1]),delimiter='\t'):
    n,t=r['new'],r.get('target','')
    if (n,t) in seen or n in names: continue
    seen.add((n,t)); k=key(n); alt=base.get(k,()) if k else ()
    if alt:
        bad+=1; print(t,n,*['   PDB: '+a+'  ['+','.join(sorted(names[a]))+']' for a in sorted(alt)],sep='\n' )
print('names with another PDB signature:',bad)
