"""joins.py KIT.. : landed rows outside r/KIT/in.txt whose file includes (through any number of steps) the source of a kit row whose text the kit changes: respell_batch.py build takes them in, so they need a claim. Reads the present HEAD in wt_cb2_g's git, writes nothing."""
import sys,re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'; G=S+'/wt_cb2_h'; sh=lambda *a: subprocess.run(['git','-C',G]+list(a),capture_output=True).stdout.decode('latin-1')
H='origin/FullDecomp-C'; src={p[-12:-4]:p for p in sh('ls-tree','-r','--name-only',H,'rebuild/src/compiled').split('\n') if re.search(r'_[0-9a-f]{8}\.cpp$',p)}
par={}
for l in sh('grep','-E','^#include "[./]*src/compiled/',H,'--','rebuild/src/compiled').split('\n'):
    m=re.search(r'([0-9a-f]{8})\.cpp:#include "\S*?([0-9a-f]{8})\.cpp"',l)
    if m: par.setdefault(m[1],set()).add(m[2])
for K in sys.argv[1:]:
    rows=open(f'{L}/r/{K}/in.txt').read().split(); ch={a for a in rows if a in src and open(f'{L}/r/{K}/e/{a}.cpp',encoding='latin-1',newline='').read()!=sh('show',f'{H}:{src[a]}')}
    hit={}; 
    def up(a,seen=()):
        for p in par.get(a,()):
            if p in ch: return p
            if p not in seen:
                q=up(p,seen+(a,))
                if q: return q
    for a in par:
        if a not in rows:
            p=up(a)
            if p: hit[a]=p
    print(K,'rows',len(rows),'changed',len(ch),'joining from outside',len(hit),' '.join(f'{a}<{p}' for a,p in sorted(hit.items())))
