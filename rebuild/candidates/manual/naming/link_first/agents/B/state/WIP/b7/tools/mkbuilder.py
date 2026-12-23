# mkbuilder.py : writes naming_batch/respell_batch_b7.py (untracked, beside the shared builder): the shared text with one change, its pk_all step reads the kit's own self_symbols lines
# ($KITSELVES), as gate step 5 does after step 3. Without it a copy whose HEAD home is a mislabelled row the kit corrects would read NEQ in the build only. The gate is not touched.
import os,sys
W=os.environ['W']; d=W+'/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch/'; t=open(d+'respell_batch.py').read(); m=os.environ['S']+'/p9_b7/mirror'
a="hk = sh(['python3', '-I', '-B', pk,"; b="nk = sh(['python3', '-I', '-B', pk,"
assert t.count(a)==1 and t.count(b)==1
e="sh(['env', 'FABLE_ROOT="+m+"', 'python3', '-I', '-B', pk,"
open(d+'respell_batch_b7.py','w').write(t.replace(a,'hk = '+e).replace(b,'nk = '+e))
import shutil; shutil.rmtree(m,ignore_errors=True); os.makedirs(m+'/rebuild/oracles')
for x in os.listdir(W):
    if x not in ('rebuild','.git'): os.symlink(W+'/'+x,m+'/'+x)
for x in os.listdir(W+'/rebuild'):
    if x!='oracles': os.symlink(W+'/rebuild/'+x,m+'/rebuild/'+x)
for x in os.listdir(W+'/rebuild/oracles'):
    if x!='self_symbols.tsv': os.symlink(W+'/rebuild/oracles/'+x,m+'/rebuild/oracles/'+x)
new={l.split('\t')[0]:l for l in open(sys.argv[1]).read().splitlines()}; L=open(W+'/rebuild/oracles/self_symbols.tsv').read().rstrip('\n').split('\n'); s={l.split('\t')[0] for l in L}
open(m+'/rebuild/oracles/self_symbols.tsv','w').write('\n'.join([new.get(l.split('\t')[0],l) for l in L]+[l for a,l in new.items() if a not in s])+'\n'); print('builder ok; mirror self lines',len(new))
