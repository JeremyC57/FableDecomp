"""cmpo.py A B: rc 0 when two objects have the same sections, relocations and symbol names (time stamp and debug left out)"""
import sys; sys.path.insert(0,'SCRATCH/lanes/CD2/tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch'); import decl_check as DC
def f(p):
    s,y=DC.read(p); s=s if isinstance(s,list) else list(s.values()); return [(q['name'],str(q.get('leader')),bytes(q['raw']),[(o,y[j]['name'],t) for o,j,t in q['rel']]) for q in s if not str(q['name']).startswith(('.debug','.drectve','.sxdata'))]   # .sxdata holds symbol numbers only
sys.exit(f(sys.argv[1])!=f(sys.argv[2]))
