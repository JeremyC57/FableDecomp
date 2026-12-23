# wsearch.py: every symbol in landed objects (census cache) and tables whose type part holds native wchar_t (_W)
import glob,re,os,sys,collections,subprocess
R='./'; S=sys.argv[1]+'/'   # run from the repository root; argument: folder with orphan_cache/ and census/cache/ (symbols per compiled row)
T=re.compile(r"\?[^\s,;|\"']*")
def nat(n):
    if '_W' not in n: return False
    n2=re.sub(r'^\?+[A-Za-z0-9_$]+@','',n)            # own identifier off
    n2=re.sub(r'[A-Za-z][A-Za-z0-9]*_W[A-Za-z0-9_]*@','@',n2) if '@@' in n2 else n2
    tail=n.split('@@',1)[1] if '@@' in n else ''
    return bool(re.search(r'_W',tail)) and bool(re.search(r'(?:^|[A-Z0-9@])_W',tail)) or bool(re.search(r'\?\$[\w]+@[A-Z0-9]*_W',n))
rows=collections.defaultdict(set); n=0
for f in glob.glob(S+'orphan_cache/*.tsv')+glob.glob(S+'census/cache/**/*.tsv',recursive=True):
    n+=1; s=open(f,errors='replace').read()
    if '_W' not in s: continue
    r=os.path.basename(f).split('.')[0]
    for m in T.findall(s):
        if nat(m): rows[m].add(r)
print('cache files',n)
for t in ('self_symbols','reloc_bindings'):
    for l in open(R+'rebuild/oracles/%s.tsv'%t,errors='replace'):
        for m in T.findall(l):
            if nat(m): rows[m].add(t+':'+'/'.join(x for x in l.split('\t')[:3] if re.fullmatch(r'(0x)?[0-9A-Fa-f]{8}',x)))
for m in sorted(rows): print(m,'|',' '.join(sorted(rows[m])[:14]),len(rows[m]))
