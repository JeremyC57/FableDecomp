import os,glob,collections,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; C=S+'census/cache/'
sp={}
for l in open(S+'research/naming_now/NAMES.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>3 and q[3].startswith('split'): sp[q[0]]=q[3]
B=collections.defaultdict(list)
for l in open('rebuild/oracles/reloc_bindings.tsv',encoding='utf-8'):
    q=l.rstrip('\n').split('\t')
    if len(q)>2 and q[1] in sp: B[q[1]].append((q[0],q[2]))
F=collections.defaultdict(list)
for f in os.listdir(C): F[f[:8]].append(f)
cache={}
def text(a):
    if a not in cache:
        fs=sorted(F.get(a,[]),key=lambda f:os.path.getmtime(C+f)); cache[a]=open(C+fs[-1],errors='replace').read() if fs else None
    return cache[a]
stale=[];cured=collections.Counter()
for t,v in B.items():
    live=set()
    for n,r in v:
        ok=[]
        for b in r.replace(',',' ').split():
            x=text(b)
            if x is None or n in x: ok.append(b)
        if not ok: stale.append((t,n,r))
        else: live.add(n)
    if any(s[0]==t for s in stale): cured['left %d names in callers'%len(live)]+=1
print('split',len(sp),'with bindings',len(B),'stale lines',len(stale),dict(cured))
open(S+'tmp1/stale_lines.tsv','w').write(''.join('\t'.join((t,sp[t],n,r))+'\n' for t,n,r in stale))
