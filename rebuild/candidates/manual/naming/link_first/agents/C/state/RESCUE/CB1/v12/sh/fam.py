import os,re,glob
W=os.environ['S']+'/wt_coord/'; D=os.environ['L']+'/v12/sh/'
P=set()
for f in ('egor_pdb_names.tsv','fablewin_pdb_names.tsv','egod_carved_names.tsv'):
    for l in open(W+'ghidra_out/'+f,encoding='latin-1'): P.update(re.findall(r'\?[^\s\t]+',l))
SS={}
for l in open(W+'rebuild/oracles/self_symbols.tsv'): q=l.split('\t'); SS.setdefault(q[0],q[1])
K=set(l.split('\t')[0] for l in open(D+'names.tsv'))
for f in sorted(glob.glob(W+'rebuild/src/compiled/*/*/*Shot*_*.cpp')):
    a=f[-12:-4]; t=open(f,encoding='latin-1').read(); m=re.search(r'^// Leaf: *(\S+)',t,re.M); s=SS.get(a) or (m[1] if m else '-')
    if s in P: continue
    print(a,'KIT' if a in K else '   ',os.path.basename(f)[:-13][:75],s[:110])
