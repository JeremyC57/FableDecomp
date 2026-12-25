"""orph.py KIT...: old self names that a kit removes (names.txt against self_symbols.tsv, and stage's RENAME.tsv) that a landed object outside the kit still defines or references.
Reads $S/orphan_cache (the gate's symbol cache, newest entry per row) through one index; rows without an entry are searched by the name's identifier in the source."""
import os,sys,re,glob,collections,pickle,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; L=S+'lanes/CB4/'; C=S+'orphan_cache/'
ix=L+'r/orph_index.pkl'
def build():
    new={}
    for e in os.scandir(C):
        a=e.name[:8]; m=e.stat().st_mtime
        if a not in new or m>new[a][0]: new[a]=(m,e.name)
    D=collections.defaultdict(list)
    for a,(m,n) in new.items():
        for l in open(C+n,errors='replace'):
            k,_,s=l.rstrip('\n').partition('\t')
            if s[:1]=='?': D[s].append((a,k))
    pickle.dump((dict(D),set(new)),open(ix,'wb'))
if not os.path.exists(ix) or '--fresh' in sys.argv: build()
D,have=pickle.load(open(ix,'rb'))
SELF=collections.defaultdict(list)
for l in open('rebuild/oracles/self_symbols.tsv',errors='replace'):
    c=l.rstrip('\n').split('\t'); SELF[c[0]].append(c[1])
files={f[-12:-4]:f for f in subprocess.run(['git','ls-files','rebuild/src/compiled/*.cpp'],capture_output=True,text=True).stdout.split()}
for k in [a for a in sys.argv[1:] if a[0]!='-']:
    rows=open(L+f'in/{k}/rows.txt').read().split(); N={}
    for l in open(L+f'in/{k}/names.txt'):
        if '=' in l: a,s=l.strip().split('=',1); N[a]=s
    old={s:a for a in rows if a in N for s in SELF.get(a,()) if not s.startswith(N[a])}
    still={s for a,v in SELF.items() if a not in N for s in v}
    old={s:a for s,a in old.items() if s not in still}; n=0
    for s,a in sorted(old.items(),key=lambda x:x[1]):
        R=[(r,m) for r,m in D.get(s,()) if r not in rows and r in files]
        for r,m in R: n+=1; print(k,'removed',a,s[:150],'|',{'D':'defined','U':'referenced'}.get(m,m),'in',r)
    miss=[r for r in files if r not in have and r not in rows]
    ids={re.match(r'\?+[0-9A-Z_]?(?:\$)?([A-Za-z_]\w+)',s).group(1):(s,a) for s,a in old.items() if re.match(r'\?+[0-9A-Z_]?(?:\$)?([A-Za-z_]\w+)',s)}
    if ids:
        rx=re.compile(r'\b('+'|'.join(map(re.escape,ids))+r')\b'); G=set(files[r] for r in miss)
        for f in G:
            m=rx.search(open(f,errors='replace').read())
            if m and len(m[1])>7: print(k,'no cache entry, source names',m[1],f[-12:-4],'(removed',ids[m[1]][1]+')')
    print('##',k,'removed names',len(old),'hits',n,'rows without a cache entry',len(miss))
