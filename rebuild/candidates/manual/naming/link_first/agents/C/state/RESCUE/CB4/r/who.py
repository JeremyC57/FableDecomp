"""who.py ROW...|FILE: which kit lists, drafts and patches of all lanes hold a row (rows.txt, in/*/src, BATCHES excluded), for the overlap check BEFORE drafting"""
import sys,glob,os,re
S='/tmp/claude-0/s/912842151751/scratchpad/'; R=[]
for a in sys.argv[1:]: R+=re.findall(r'\b0[01][0-9a-f]{6}\b',open(a).read()) if os.path.exists(a) else [a]
R=list(dict.fromkeys(R)); H={r:set() for r in R}
landed=set()
for f in glob.glob(S+'codex_review/kits/*/rows.txt')+glob.glob(S+'lanes/CB?/in/*/rows.txt')+glob.glob(S+'lanes/CB2/*/rows.txt')+glob.glob(S+'lanes/CB2/r/*/rows.txt')+glob.glob(S+'lanes/CB2/*_all.txt')+glob.glob(S+'lanes/CB?/*.rows'):
    t=open(f,errors='replace').read()
    for r in R:
        if r in t: H[r].add(f[len(S):].replace('/rows.txt','').replace('codex_review/',''))
for f in glob.glob(S+'lanes/CB?/in/*/src/*.cpp'):
    r=os.path.basename(f)[:8]
    if r in H: H[r].add(f[len(S)+6:-17])
for f in glob.glob(S+'lanes/CB2/*.patch')+glob.glob(S+'lanes/CB1/k/*.patch')+glob.glob(S+'lanes/CB1/later/**/*.patch',recursive=True):
    if os.path.getsize(f)>4e6: continue
    t=open(f,errors='replace').read()
    for r in R:
        if f'_{r}.cpp' in t: H[r].add(f[len(S)+6:])
for r in R: print(r,' '.join(sorted(H[r])) or '-')
