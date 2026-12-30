"""may.py KIT ROWS SRC HEADOBJ NEWOBJ IN OUT : home_change.py's report (HEAD's, unchanged) on the rows' own functions; lines that need a MAY or HOME_CHANGE line are printed"""
import sys,os,re
_K,_R,_S,ho,no,inp,out=sys.argv[1:8]; sys.argv=sys.argv[:1]
sys.dont_write_bytecode=True; from base import *
D=W+'tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit'; sys.path[:0]=[D,os.path.dirname(D)]
import home_change as h
SE={}
for l in open(W+'rebuild/oracles/self_symbols.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t'); SE.setdefault(q[0],q[1] if len(q)>1 else '')
def leaf(p):
    m=re.search(r'^// Leaf:\s*(\S+)',open(p,encoding='latin-1').read(),re.M); return m[1] if m else None
m=out+'.measure'; A=os.path.abspath
with open(m,'w') as w:
    for r in open(_R).read().split():
        lh=SE.get(r) or leaf(W+'rebuild/src/compiled/'+ent[r]['Source']) or '?'; ln=leaf(_S+'/%s.cpp'%r) or lh; w.write('\t'.join((r,A(ho+'/%s.obj'%r),A(no+'/%s.obj'%r),lh,ln))+'\n')
L,bad=h.read(inp); print(_K,'HOME_CHANGE lines',len(L),'faults',list(bad)); so=sys.stdout; os.chdir(W); sys.stdout=open(out,'w')
try: rc=h.report(inp,m)
finally: sys.stdout.close(); sys.stdout=so
print('rc',rc)
