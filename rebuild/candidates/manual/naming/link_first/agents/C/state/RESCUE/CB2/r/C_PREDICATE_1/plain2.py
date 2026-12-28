import re,sys
import rnd; from rnd import *; from plain import pl
sys.path.insert(0,S+'/lanes/CB2/tmp/ptrial'); from order import order
HOME={'GA':45,'G2':53,'G3':53,'G4':90,'G5':30,'DA':84,'D2':33,'D3':55,'D4':70,'D5':88}
def code(q):
    if q.startswith('?Main@'): return 'Main:'+q[6:22]
    n=q.count('?$CPredicate_And@'); z='A' if n==0 else str(n)
    if 'CIsThingAlive' not in q: return q[:22]
    if q.startswith('??_G'): return 'G'+z
    if q.startswith('??1'): return 'D'+z
    if q.startswith('??0'): return ('C' if q.endswith('ABV01@@Z') else 'X')+z
    if q.startswith('?Clone'): return 'K'+z
    if q.startswith('??R'): return 'R'+z
    return q[:22]
def run2(j):
    n,a,t,fl=j; r=run(j)[2]
    if r.startswith('ERR'): return n,a,r[:260]
    ob=O+'%s_%s/%s.obj'%(n,a,a); own,_,d=r.partition(' | '); E=dict(os.environ,L=B1); h=subprocess.run(['python3',B1+'/t/homes.py',ob],env=E,capture_output=True,text=True).stdout
    return n,a,own[:16]+' | '+' '.join('%s=%s'%(code(x),y) for x,y in re.findall(r'DIFFERS (\S+).*?(\d+)\)\)\]',h))+' | has '+' '.join(sorted({code(k) for k,_,_ in order(ob) if 'CIsThingAlive' in k}))
def rep2(J,n=3):
    with cf.ThreadPoolExecutor(n) as ex:
        for x in ex.map(run2,J): print('%-13s %s %s'%x,flush=True)
TB='inline CScriptThing::~CScriptThing() { }\n'
def pl2(a,root,sw=('EMPTY_SCRIPT_ALIVE_CTOR_PASS31','BANDIT_CAMP_ASSASSIN_INCLASS_MAIN_PASS30'),thing=True,**k):
    t=pl(a,root,sw=sw,**k); x='\nnamespace NScript {\n'; assert t.count(x)==1
    return t.replace(x,'\n'+(TB if thing else '')+x[1:])
if __name__=='__main__':
    J=[]
    for a in A:
        k=K[a]
        for nm,root in (('A_class',['T%d'%k]),('clone',['K%d'%k]),('clone_D',['K%d'%k,'D%d'%k]),('ctor',['X%d'%k]),('clones',['K%d'%n for n in range(2,k+1)]),('allclasses',['T%d'%n for n in range(2,k+1)]),('and_clone',['O%d'%n for n in range(2,k+1)]+['K%d'%k])):
            J.append((nm,a,pl2(a,root),F0)); J.append((nm+'_nX',a,pl2(a,root,ctor=nm in('ctor','and_clone')),F0))
            if nm in('A_class','clone'): J.append((nm+'_noK',a,pl2(a,root,clA=False),F0)); J.append((nm+'_noT',a,pl2(a,root,thing=False),F0)); J.append((nm+'_noA',a,pl2(a,root,sw=('EMPTY_SCRIPT_ALIVE_CTOR_PASS31',)),F0)); J.append((nm+'_noTA',a,pl2(a,root,sw=('EMPTY_SCRIPT_ALIVE_CTOR_PASS31',),thing=False),F0))
    rep2(J)
