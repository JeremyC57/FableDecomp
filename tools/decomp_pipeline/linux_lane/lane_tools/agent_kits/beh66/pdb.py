import sys,os,re
W=os.environ['W']; G=W+'/ghidra_out/'
sets={'egor':G+'egor_pdb_names.tsv','fwin':G+'fablewin_pdb_names.tsv','egod':G+'egod_carved_names.tsv'}
data={}
for k,f in sets.items():
    data[k]=[l.rstrip('\n').split('\t') for l in open(f,errors='replace') if not l.startswith('#')]
cls=sys.argv[1]; pat=sys.argv[2] if len(sys.argv)>2 else r'(\?\?0|\?Alloc@|\?Update@|\?\?_7)'
kre=re.compile(r'(@|\?\?[0-9_][0-9A-Z]?)'+re.escape(cls)+'@@')
res={}
for k,rows in data.items():
    for r in rows:
        n=r[1] if k!='egod' else r[0]
        if kre.search(n) and re.search(pat,n):
            # only names whose own class is cls
            res.setdefault(n,[]).append(k+(':'+r[0] if k!='egod' else ''))
for n,v in sorted(res.items()): print(n,' '.join(v))
