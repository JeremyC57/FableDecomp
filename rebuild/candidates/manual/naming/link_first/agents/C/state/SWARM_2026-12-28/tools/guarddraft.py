import re,sys,os,glob,subprocess,collections
S='/tmp/claude-0/s/912842151751/scratchpad/'
src=open(S+'swarm/tool/msvcguard.py').read(); ns={}
exec("import re,collections\n"+src[src.index('P=re.compile'):src.index('n=f=0')],ns); bare=ns['bare']
H={}
for l in subprocess.run(['git','-C',S+'wt_coord','ls-files','rebuild/src'],capture_output=True,text=True).stdout.split('\n'):
    m=re.search(r'([0-9a-f]{8})\.cpp$',l)
    if m: H[m[1]]=S+'wt_coord/'+l
empty=0
for d in sys.argv[1:]:
    out=[]; d=d[len(S):] if d.startswith(S) else d; fs=sorted(glob.glob(S+d+'/*.cpp'))   # 2026-12-29: an absolute path is taken too; a folder without a text is an error, not a 0
    if not fs: print('NO FILE in',S+d); empty=1; continue
    for f in fs:
        a=re.search(r'([0-9a-f]{8})\.cpp$',f)
        if not a: continue
        new=bare(open(f,errors='replace').read())-(bare(open(H[a[1]],errors='replace').read()) if a[1] in H else collections.Counter())
        if new: out.append(a[1])
    print(d.split('/')[-2],len(out),' '.join(out)[:900])
if empty or len(sys.argv)<2: sys.exit(2)
