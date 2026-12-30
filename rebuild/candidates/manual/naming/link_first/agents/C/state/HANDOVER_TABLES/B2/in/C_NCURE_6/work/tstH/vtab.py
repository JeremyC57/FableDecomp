"""vt.py OBJ: slot symbols of every class table F* in an object"""
import sys,re,struct
sys.path.insert(0,'SCRATCH/lanes/CB3/nc6/tstH')
sys.path.insert(0,'SCRATCH/wt_cb3_t/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch')
import decl_check as DC
def tables(o):
    s,y=DC.read(o);T={}
    for q in (y if isinstance(y,list) else y.values()):
        if q and str(q.get('name','')).startswith('??_7') and q.get('sec',0)>0:
            sec=s[q['sec']] if isinstance(s,dict) else s[q['sec']-1]
            T[q['name']]=[(y[j]['name']) for a,j,t in sorted(sec['rel'])]
    return T
if __name__=='__main__':
    for n,v in tables(sys.argv[1]).items():print(n,len(v),v[:3])
