#!/usr/bin/env python3
"""precheck.py <L> <run>...: T3 mentions (land_check's own t3_mentions) of every row, and a class-token census of each new self over
rebuild/src outside the runs (definition or inline body in a class of that name). Run from the repo."""
import sys,re,glob,importlib.util,csv
spec=importlib.util.spec_from_file_location('lc','tools/decomp_pipeline/linux_lane/lane_tools/coordinator/land_check.py'); m=importlib.util.module_from_spec(spec); spec.loader.exec_module(m)
L=sys.argv[1]; runs={}; selfs={}
for r in sys.argv[2:]:
    for l in open(f'{L}/{r}/rows.txt'):
        a=l.strip().lower().replace('0x','')
        if a: runs[a]=r
    for x in csv.reader(open(f'{L}/{r}/SELF_SYMBOLS.tsv'),delimiter='\t'):
        if x and re.fullmatch(r'(0x)?[0-9a-fA-F]{8}',x[0]): selfs[x[0].lower().replace('0x','')]=x[1]
import os
rl=f'{L}/relabel.tsv'
if os.path.exists(rl):
    bad=[]
    for i,l in enumerate(open(rl).read().splitlines()):
        c=l.split('\t')
        if not l.strip(): continue
        if not re.fullmatch(r'[0-9a-f]{8}',c[0]) or len(c)!=3 or '::' in c[2] or not c[1] or not c[2]: bad.append((i+1,l[:100]))
    print('RELABEL:', 'BAD '+str(bad) if bad else 'ok')
    if bad: sys.exit('relabel.tsv: address (8 lowercase hex), full class, bare method name; no header row (GOTCHAS)')
t3=m.t3_mentions()
print('T3:',{a:(runs[a],t3[a]) for a in runs if a in t3} or 'none')
files={}
for p in glob.glob('rebuild/src/**/*.cpp',recursive=True):
    mm=re.search(r'_([0-9a-f]{8})\.cpp$',p)
    if mm: files[mm.group(1)]=re.sub(r'//[^\n]*','',open(p,errors='replace').read())
for a,sym in sorted(selfs.items()):
    if sym.startswith('??'):
        cls=sym[3:].split('@')[0]; meth={'0':cls,'R':'operator()','4':'operator='}.get(sym[2],None)
        if meth is None: print(a,runs.get(a),sym[:60],'(special: check by hand)'); continue
    else:
        mm=re.match(r"\?(\w+)@(\w+)@",sym)
        if not mm: print(a,runs.get(a),sym[:70],"(special: check by hand)"); continue
        meth,cls=mm.groups()
    pd=re.compile(r'\b'+re.escape(cls)+r'::'+re.escape(meth)+r'\s*\(')
    pb=re.compile((r'\b' if meth[0].isalpha() else '')+re.escape(meth)+r'\s*\([^;{}\n]*\)[^;{}\n]*\{')
    pc=re.compile(r'\b(class|struct)\s+'+re.escape(cls)+r'\b[^;]*\{')
    hits=[b for b,t in files.items() if b not in runs and cls in t and (pd.search(t) or (meth in t and pb.search(t) and pc.search(t)))]
    print(f"{a}\t{runs.get(a)}\t{cls}::{meth}\t{' '.join(hits) or '-'}")
