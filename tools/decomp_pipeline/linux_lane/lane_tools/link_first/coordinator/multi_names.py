"""multi_names.py: names that two or more landed rows define (table line first, else the full Leaf line; EH unwind rows left out). Run in the repo root with S set; writes $S/multi_names.tsv.
2026-12-23 17:05: 139 names, 620 rows, 613 of them in the RS5 lists."""
import re,glob,collections,os,sys
S=os.environ['S']
have={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='utf-8',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if len(q)>1: have[q[0]]=q[1]
by=collections.defaultdict(list); fun=set()
for f in glob.glob('rebuild/src/compiled/*/*/*.cpp'):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',f)
    if not m: continue
    a=m[1]; t=open(f,encoding='utf-8',errors='replace').read()
    if 'funclet block offset' in t or a>='01200000': continue
    n=have.get(a); src=''
    if not n:
        m2=re.search(r'^// Leaf:\s*([?@_]\S+)',t[:4000],re.M); n=m2[1] if m2 else None; src='*'
    if n and '?A0x' not in n: by[n].append((a+src, 'static' if re.search(r'^(// .*file.?static|static\b)',t,re.M|re.I) else ''))
d={n:v for n,v in by.items() if len(v)>1}
print('names at several addresses',len(d),'rows',sum(map(len,d.values())),'with static',sum(any(s for _,s in v) for v in d.values()))
pdb=set()
for g in('egor','fablewin'):
    for l in open('ghidra_out/%s_obj_functions.tsv'%g,encoding='utf-8',errors='replace'):
        q=l.rstrip('\n').split('\t')
        if len(q)>6: pdb.add(q[6])
print('names the PDBs have',sum(n in pdb for n in d))
with open(S+'/multi_names.tsv','w') as f:
    for n,v in sorted(d.items(),key=lambda x:-len(x[1])): f.write('%d\t%s\t%s\t%s\n'%(len(v),'pdb' if n in pdb else '-',n,' '.join(a for a,_ in v)))
