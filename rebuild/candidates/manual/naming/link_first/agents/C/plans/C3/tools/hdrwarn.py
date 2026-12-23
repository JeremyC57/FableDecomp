"""hdrwarn.py: the gate's own header policy (coordinator/kit/hdr_gate.py warnings()) on HEAD text against new text of every PROVEN row -> tmp/hdrwarn.tsv (row, gained warnings)."""
import sys,os
sys.dont_write_bytecode=True; W=os.environ['FABLE_ROOT']; os.chdir(W); H=os.path.dirname(os.path.abspath(__file__)); T=os.path.dirname(H)
sys.path[:0]=[W+'/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit',H]
import hdr_gate as G
from work import ent,src,RD
cat=G.catalog(); out=[]
def rd(p): return open(p,encoding='latin1').read()
R=[(r[0],T+'/tmp/fin/'+os.path.basename(src(ent,r[0]))) for r in RD('final.tsv') if r[1]=='PROVEN']+[(r[0],T+'/tmp/fin/thin_%s.cpp'%r[0]) for r in RD('thin.tsv') if r[1]=='PROVEN']
th={a for a,p in R if '/thin_' in p}
for a,p in R:
    if a in th and '/thin_' not in p: continue
    q='rebuild/src/compiled/'+ent[a]['Source'].replace('\\','/'); m=G.module_of(q,cat)
    o,n=set(G.warnings(rd(q),q,m)),set(G.warnings(rd(p),q,m)); out.append((a,'; '.join(sorted(map(str,n-o))) or '-'))
open(T+'/tmp/hdrwarn.tsv','w').writelines('\t'.join(x)+'\n' for x in out); print(len(out),'rows',sum(1 for x in out if x[1]!='-'),'gain a warning')
