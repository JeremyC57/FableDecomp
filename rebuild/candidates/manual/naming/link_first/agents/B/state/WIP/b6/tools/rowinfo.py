"""rowinfo.py KDIR : oracle name, catalog Module/Name and descriptive line of every row of KDIR/src (wt2 tables)"""
import re,sys,glob,os
W='/opt/fable_lane/p9_b6/wt2/rebuild/'; s=open(W+'build_candidates.ps1',encoding='utf-8-sig').read(); C={}
for b in re.findall(r"\[pscustomobject\]@\{(.*?)\n    \}",s,re.S):
    kv=dict(re.findall(r"(\w+) = '([^']*)'",b)); C[kv.get('Address','').lower()]=kv
O={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'oracles/auto-re-candidates.tsv',encoding='utf-8') if '\t' in l}
D={l.split('\t')[0]:l.rstrip('\n') for l in open(W+'oracles/descriptive_names.tsv',encoding='utf-8')}
for f in sorted(glob.glob(sys.argv[1]+'/src/*.cpp')):
    a=os.path.basename(f)[:-4]; k=C.get(a,{}); print(a,'|',O.get(a),'|',k.get('Module'),'|',k.get('Name'),'|',D.get(a,'')[9:300])
