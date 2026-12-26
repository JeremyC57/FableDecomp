"""incchg.py KIT BASE : headers (and landed row files a thin row includes) that the kit's rows reach and that changed between BASE (the commit the kit was built on) and HEAD of the tree in the
current folder. Reads every #include, switches ignored, so it can name too many, never too few. 0 = the build stands on the new head."""
import sys,os,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; K,B=sys.argv[1:3]; X=S+'/codex_review/kits/'+K+'/stage/'
sh=lambda *c: subprocess.run(c,capture_output=True,text=True).stdout
ch={l for l in sh('git','diff','--name-only',B,'HEAD','--','rebuild/include','rebuild/src/compiled').split('\n') if l}
inc=re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]',re.M)
def read(p):
    for q in (X+p,p):
        if os.path.exists(q): return open(q,errors='replace').read()
seen={}
def walk(p,frm):
    if p in seen: return
    t=read(p)
    if t is None: return
    seen[p]=frm
    for i in inc.findall(t):
        for c in (os.path.normpath('rebuild/include/'+i),os.path.normpath(os.path.dirname(p)+'/'+i),os.path.normpath('rebuild/include/'+re.sub(r'^\.\./','../',i))):
            if os.path.exists(X+c) or os.path.exists(c): walk(c,p); break
rows=[os.path.relpath(os.path.join(r,f),X) for r,_,fs in os.walk(X+'rebuild/src') for f in fs]; hit={}
for r in rows:
    seen={}; walk(r,''); 
    for p in seen:
        if p in ch and not os.path.exists(X+p): hit.setdefault(p,[]).append(r[-12:-4])
print('INCCHG',K,'base',B,'rows',len(rows),'changed files in the tree',len(ch),'reached',len(hit))
for p in sorted(hit): print(' ',p,len(hit[p]),' '.join(hit[p][:8]))
