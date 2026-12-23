"""final.py [row ...]: the union of all accepted edits per row, compiled once more (obj/final, source proven/<row>.cpp) with the strict test:
 own function: code equal to retail (address fields masked); callee names as before, or changed only where a spelling edit changes them;
 every target copy EQ its home (or gone); every OTHER function the object newly emits or changes is compared with the landed row of its name, if there is one
 (names from oracles/reloc_bindings.tsv and this list), and must equal it. Writes tmp/final.tsv: row, result, edits, own, targets, new functions without home, bad ones."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *; import causes
from collections import defaultdict,Counter
C=causes.C; T=[l.rstrip('\n').split('\t') for l in open(ME+'/tmp/copies.tsv')]; HOME={t[0]:t[1] for t in T}; J=causes.J
CATA={l.split('\t')[0] for l in open(ME+'/tmp/catalog.tsv')}
for l in open(os.environ['FABLE_ROOT']+'/rebuild/oracles/reloc_bindings.tsv'):
    p=l.rstrip('\n').split('\t')
    if p[1] in CATA and p[0].startswith('?'): HOME.setdefault(p[0],p[1])
SPECIAL={'V_TELEPORT','V_MOVIEDTOR','V_THINGDTOR','NULLCHAR','COUNTER','V_NOCASE'}; SPELL={'NULLCHAR','COUNTER','V_NOCASE'}; WH={'W_CLASS','W_NEEDCTOR','W_WAVE'}
ST={c:{l.split('\t')[0]:l.split('\t')[1] for l in open(f'{ME}/tmp/trial_{c}.tsv')} for c in causes.ORDER}
SD={l.split('\t')[0]:l.rstrip('\n').split('\t') for l in open(ME+'/tmp/trial_SCRIPTDTOR.tsv')}
def plan():
    P=defaultdict(dict)
    for c in causes.ORDER:
        for t in T:
            a=t[2]
            if not C[c]['sel'](t) or not(ST[c].get(a)=='PASS' or c in SPECIAL): continue
            if c=='SUSPEND_DECL' and ST['SUSPEND_STOP'].get(a)=='PASS': continue
            if c=='V_NOCASE' and t[0][:4] not in('??9C','?Get'): continue
            if c=='NULLCHAR' and a=='00ece460': continue
            P[a].setdefault(c,[]).append(t[0])
    return P
_h={}
def homef(m):
    if m not in _h:
        a=HOME.get(m); _h[m]=None
        if a:
            if not os.path.exists(opath(a)):
                if build(a): return None
            _h[m]=funcs(opath(a)).get(m)
    return _h[m]
def run(a,P):
    s=source(a); E=P[a]; used=[]
    wh=[c for c in E if c in WH or c.startswith('V_CLASSVEC')]
    for c in causes.ORDER:
        if c not in E: continue
        if wh and c not in wh: used.append('('+c+')'); continue        # the class from the shared header covers it
        n=C[c]['edit'](a,s,E[c])
        if n is None: return ['PLAN_FAIL',c]
        s=n; used.append(c)
    r=build(a,'final',src=s,overlay=ME+'/hdrc',force=True)
    if r: return ['COMPILE_FAIL',','.join(used),r[-200:].replace('\n',' ')]
    f,g=funcs(opath(a)),funcs(opath(a,'final')); l=leaf_of(a,f); o=verdict(f[l],g[l]) if l in g else 'GONE'; tg={m for c in E for m in E[c]}
    k=Counter(); still=[]
    for m in tg:
        v='gone' if m not in g else verdict(g[m],homef(m)); k[v]+=1
        if v not in('gone','EQ'): still.append(m)
    new=[m for m in g if m!=l and m not in tg and not(m in f and verdict(f[m],g[m])=='EQ')]; bad=[];nohome=[]
    for m in new:
        h=homef(m)
        if h is None: nohome.append(m)
        elif verdict(g[m],h)!='EQ':
            if not(m in f and verdict(f[m],h)!='EQ'): bad.append(m)
    oknames=o=='EQ' or (o=='NAMES' and set(E)&SPELL)
    res='PASS' if oknames and not still and not bad else 'BAD_NEW' if oknames and not still else 'STILL' if oknames else 'OWN_'+o
    os.makedirs(ME+'/proven',exist_ok=True)
    if res in('PASS','BAD_NEW') or set(E)&{'V_MOVIEDTOR','V_THINGDTOR'}: open(f'{ME}/proven/{a}.cpp','w').write(s)
    return [res,','.join(used),o,' '.join('%s:%d'%x for x in k.items()),' '.join(nohome),' '.join(bad),' '.join(still)]
if __name__=='__main__':
    P=plan(); A=sys.argv[1:] or sorted(P); p=ME+'/tmp/final.tsv'; done={l.split('\t')[0] for l in open(p)} if os.path.exists(p) and not sys.argv[1:] else set()
    g=open(p,'a') if not sys.argv[1:] else sys.stdout; K=Counter()
    for a in A:
        if a in done: continue
        if set(P[a])=={'SCRIPTDTOR'}:                                    # already compiled alone, on this very text: every other function unchanged (side empty)
            q=SD[a]; assert q[2]=='EQ' and q[6]=='side '; import shutil; shutil.copy(f'{ME}/obj/t_SCRIPTDTOR/{a}.cpp',f'{ME}/proven/{a}.cpp'); r=['PASS','SCRIPTDTOR','EQ','EQ:%d'%len(P[a]['SCRIPTDTOR']),'','','']
        else: r=run(a,P)
        K[r[0]]+=1; g.write('\t'.join([a]+r)+'\n'); g.flush()
    print(len(A),dict(K))
