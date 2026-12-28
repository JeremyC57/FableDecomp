import subprocess,sys,os,re
S=os.environ['S']; K='rebuild/candidates/manual/naming/link_first/agents/C/kits/'
g=lambda *a:subprocess.run(['git',*a],capture_output=True)
log=g('log','origin/FullDecomp','--since=2026-12-15','--format=%H\t%s').stdout.decode().splitlines()
for k in sys.argv[1:]:
    c=[l.split('\t') for l in log if re.search(r'\(LF kit '+re.escape(k)+r'\)',l)]
    if not c: print(k,'NO-LAND-COMMIT'); continue
    h=c[0][0]
    a={};
    for l in g('ls-tree','-r',h,'--','rebuild/src','rebuild/tests','rebuild/include').stdout.decode().splitlines():
        m,p=l.split('\t',1); a[p]=m.split()[2]
    st=g('ls-tree','-r','origin/FullDecomp-C','--',K+k+'/stage').stdout.decode().splitlines()
    src='git'
    if st: st={l.split('\t',1)[1].split('/stage/',1)[1]:l.split()[2] for l in st}
    else:
        src='disk'; d=f'{S}/codex_review/kits/{k}/stage'; fs=[os.path.join(r,f) for r,_,ff in os.walk(d) for f in ff]
        st={}
        if fs:
            o=g('hash-object','--no-filters',*fs).stdout.decode().split(); st={os.path.relpath(f,d):x for f,x in zip(fs,o)}
    bad=[p for p in st if p in a and a[p]!=st[p]]; miss=[p for p in st if p not in a]
    print(k,h[:10],src,len(st),'differ',len(bad),'absent',len(miss),bad[:2],miss[:2])
