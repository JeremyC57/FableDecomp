"""hdrsince.py KIT BASE : files that origin/FullDecomp-C changed since BASE and that reach the kit: headers in the include closure of a kit row (stage text over the head's text), row sources and tests of the kit.
(main, 2026-12-27, C_PGUIDEF_1: the comparison must say so when a header of a landed kit reaches a row)"""
import sys,os,re,subprocess,functools
S='/tmp/claude-0/s/912842151751/scratchpad/'; K,B=sys.argv[1:3]; W=S+'wt_cb2_g'; H=sys.argv[3] if len(sys.argv)>3 else 'origin/FullDecomp-C'; ST=S+'codex_review/kits/%s/stage/'%K
g=lambda *a: subprocess.run(['git','-C',W]+list(a),capture_output=True,text=True,errors='replace').stdout
allf=set(g('ls-tree','-r','--name-only',H,'rebuild/include','rebuild/src','rebuild/tests').split('\n')); ch=set(g('diff','--name-only',B,H,'--','rebuild').split('\n'))-{''}
@functools.lru_cache(None)
def text(p): return open(ST+p,errors='replace').read() if os.path.exists(ST+p) else (g('show',H+':'+p) if p in allf else None)
@functools.lru_cache(None)
def inc(p):
    o=[]
    for n in re.findall(r'(?m)^\s*#\s*include\s*["<]([^">]+)[">]',text(p) or ''):
        n=n.replace('\\','/')
        for c in (os.path.normpath(os.path.join(os.path.dirname(p),n)),os.path.normpath('rebuild/include/'+n),os.path.normpath('rebuild/include/stlport/'+n)):
            if c in allf or os.path.exists(ST+c): o.append(c); break
    return o
rows=[l.split()[0].lower() for l in open(S+'codex_review/kits/%s/rows.txt'%K) if l.strip()]; src={}
for p in list(allf)+[os.path.relpath(os.path.join(d,f),ST) for d,_,fs in os.walk(ST) for f in fs]:
    m=re.search(r'src/compiled/.*_([0-9a-f]{8})\.cpp$',p)
    if m and m[1] in rows: src[m[1]]=p
hit={}
for a in rows:
    seen=set(); q=[src[a]]
    while q:
        p=q.pop()
        if p in seen: continue
        seen.add(p); q+=inc(p)
    for p in seen&ch: hit.setdefault(p,[]).append(a)
own={p for p in ch if os.path.exists(ST+p)}
print('HDRSINCE',K,B,'..',g('rev-parse','--short=10',H).strip(),'rows',len(rows),'with a source',len(src),'changed files',len(ch),'reaching',len(hit),'staged files changed there',sorted(own))
for p,r in sorted(hit.items()): print('  ',p,len(r),*r[:8])
