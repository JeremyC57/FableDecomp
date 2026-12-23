"""reldiff.py OLD.obj NEW.obj LEAFSUBSTR [NEWLEAFSUBSTR] : relocation symbols of the graded function that differ, by offset"""
import os,sys
W=os.environ['W']; sys.path.insert(0,os.path.join(W,'tools/decomp_pipeline/linux_lane/lane_tools/coordinator'))
from objeq_rename import coff
def rel(o,l):
    secs,syms=coff(o)
    for s in syms.values():
        if (s['cls']==2 or s['cls']==3 and s['name']==l) and s['sec']>0 and l in s['name'] and secs[s['sec']-1]['name'].startswith('.text'):
            nx=[q['value'] for q in syms.values() if q['sec']==s['sec'] and q['cls'] in (2,3) and q['value']>s['value'] and not q['name'].startswith(('$','.'))]
            e=min(nx) if nx else 1<<30; return {off-s['value']:syms[si]['name'] for off,si,t in secs[s['sec']-1]['rel'] if s['value']<=off<e}
    sys.exit('no '+l+' in '+o)
a,b=rel(sys.argv[1],sys.argv[3]),rel(sys.argv[2],sys.argv[4] if len(sys.argv)>4 else sys.argv[3])
if set(a)!=set(b): print('OFFSETS DIFFER',len(a),len(b))
for p in sorted({(a[k],b[k]) for k in a if k in b and a[k]!=b[k]}): print('\t'.join(p))
