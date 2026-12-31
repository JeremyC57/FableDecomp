"""callkit.py KIT... : callnames.py over every renamed home (names.txt) of the kits; prints only callers outside the kit whose census name is not the new one"""
import sys,os,re,subprocess
import os; os.chdir(os.environ.get('TREE_AT_HEAD','/tmp/claude-0/s/912842151751/scratchpad/wt_coord'))   # never the build tree
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB1/clash/'
H=dict(l.split('\t')[:2] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l)
for K in sys.argv[1:]:
    rows=set(open(L+f'in/{K}/rows.txt').read().split()); n=dict(l.rstrip('\n').split('=',1) for l in open(L+f'in/{K}/names.txt') if '=' in l)
    n={a:x for a,x in n.items() if H.get(a)!=x}
    o=subprocess.run(['python3','/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/r/callnames.py',*sorted(n)],capture_output=True,text=True); a=None; bad=0; tot=0
    if o.returncode: print(K,'ERROR',o.stderr[-300:])
    for l in o.stdout.split('\n'):
        m=re.match(r'([0-9a-f]{8}) call sites (\d+)',l)
        if m: a=m[1]; tot+=int(m[2]); continue
        if '<-' not in l: continue
        k,w=l.strip().split(' <- '); out=[x for x in w.split()[1:] if x[:8] not in rows]
        if out and n[a][:170] not in k.split(' | '): bad+=1; print(K,a,n[a][:90],'\n     ',k[:120],'<-',*out)
    print(K,'renamed homes',len(n),'call sites',tot,'groups to look at',bad)
