"""emitter.py kNN OBJROOT < lines of neqpre.py (STOP ADDR GAINED|CHANGED used|unused SIZE v HOME SYMBOL): for each unused copy a landed row outside the kit whose object (FullDecomp's text, compiled in wt3) holds
the identical copy (comdat_cmp): prints the pkd.tsv line, or NONE. Reads the orphan cache for the definers."""
import sys,os,subprocess,collections,glob
P='LANEROOT/p9_b6/'; k,O=sys.argv[1:3]; C='LANEROOT/orphan_cache/'; CMP=P+'wt2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
W=[l.rstrip('\n').split(' ',7) for l in sys.stdin if l.startswith('STOP')]; W=[(q[1],q[3],q[7].split(' ')[-1]) for q in W]
kit={os.path.basename(f)[:8] for f in glob.glob(P+k+'/thin/*.cpp')}; syms={s for _,_,s in W}; D=collections.defaultdict(set)
for e in os.scandir(C):
    if e.name.endswith('.tsv') and e.name[:8] not in kit:
        t='\n'+open(e.path,encoding='utf-8',errors='replace').read()
        for s in syms:
            if '\nD\t'+s+'\n' in t: D[s].add(e.name[:8])
objs={}
def obj(a):
    if a not in objs:
        f=glob.glob(f'{P}wt3/rebuild/src/compiled/*/*/*_{a}.cpp'); o=f'{P}try/g3_{a}/{a}.obj'; objs[a]=None
        if f: subprocess.run(['bash',P+'w2/v/g3.sh',f[0],a],capture_output=True,text=True); objs[a]=o if os.path.exists(o) else None
    return objs[a]
done={}
for a,u,s in W:
    r=done.get(s)
    for e in ([r] if r else [])+sorted(D[s])[:14]:
        o=obj(e)
        if o and subprocess.run(['python3',CMP,s,f'{O}/n/{a}.obj',o],capture_output=True,text=True).stdout.rstrip().endswith('IDENTICAL'): r=e; done[s]=e; print(f'{a}\t{s}\t{e}\t# {u}'); break
    else: print('NONE',a,u,s[:120],len(D[s]),'definers')
