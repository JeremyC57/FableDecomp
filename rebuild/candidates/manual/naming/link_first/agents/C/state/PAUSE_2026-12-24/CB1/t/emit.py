# emit.py TARGET LEAF PATTERN: every landed unit naming PATTERN is compiled; those whose object defines LEAF: its bytes against TARGET and the NEQ copies pk_all finds (an NEQ of a row's own leaf excluded by --leaf)
import sys,os; sys.path.insert(0,os.environ['L']+'/t')
from concurrent.futures import ThreadPoolExecutor as TP
from lib import *
sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
t,l,p=sys.argv[1:4]; s2a={'rebuild/src/compiled/'+kv.get('Source',''):a for a,kv in cat().items()}
fs=subprocess.run(['grep','-rlE',p,'rebuild/src/compiled'],capture_output=True,text=True,cwd=W).stdout.split(); os.makedirs(L+'/obj/em',exist_ok=True)
def go(f):
    a=s2a.get(f); 
    if not a or a==t: return
    o=L+'/obj/em/%s.obj'%a
    if os.path.exists(o): os.unlink(o)
    cc(f,o,flags(a))
    if not os.path.exists(o): return a,'NO_OBJ'
    if l not in {y['name'] for y in coff(o)[1].values() if y.get('sec',y.get('section',1))>0}: return a,'-'
    r=subprocess.run(['python3','-I','-B',LT+'/pk_all/pk_all.py',o,t,'--leaf='+l,'--tsv','--nohome=rebuild/oracles/nohome_copies.tsv','--reach-vtables'],capture_output=True,text=True,cwd=W).stdout
    own=(selfs().get(a) if hasattr(selfs(),'get') else '')
    return a,'EMITS',[tuple(x.split('\t')[k] for k in (0,2,4,5,6,8,9)) for x in r.split('\n') if 'NEQ' in x.split('\t')[0]]
with TP(3) as ex:
    for r in ex.map(go,fs):
        if r and r[1]!='-': print(*r)
