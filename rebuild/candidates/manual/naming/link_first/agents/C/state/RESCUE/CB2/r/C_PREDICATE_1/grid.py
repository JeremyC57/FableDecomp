# grid of header switches, dtor forms, helpers and flags: sizes against Fable.exe
import sys,os,re,itertools; sys.path.insert(0,os.environ['S']+'/tmp1/mv'); sys.dont_write_bytecode=True; from v import *
R=S+'/lanes/CB2/r/C_PREDICATE_1/'; exec(open(R+'mkp.py').read().split('W={')[0])
T2,T3,T4,T5=[M(k) for k in (2,3,4,5)]; NS='NScript@@'
WANT={'??_GCIsThingAlive@NScript@@UAEPAXI@Z':45,'??1CIsThingAlive@NScript@@UAE@XZ':84,'??_G'+T2+'UAEPAXI@Z':53,'??1'+T2+'UAE@XZ':33,'??_G'+T3+'UAEPAXI@Z':53,'??1'+T3+'UAE@XZ':55,'??_G'+T4+'UAEPAXI@Z':90,'??1'+T4+'UAE@XZ':70,'??_G'+T5+'UAEPAXI@Z':30,'??1'+T5+'UAE@XZ':88,
 '??0'+T2+'QAE@ABV01@@Z':59,'??0'+T3+'QAE@ABV01@@Z':85,'??0'+T4+'QAE@ABV01@@Z':52,'??0'+T5+'QAE@ABV01@@Z':78}
SN={k:re.sub(r'^(\?\?_?[01G]).*',r'\1',k)+('A' if 'CPredicate_And' not in k else str(k.count('CIsThingAlive@')+k.count('V12@@'))) for k in WANT}
def go(name,cases,j=3):
    J=[(n,t,f,[R+'inc']) for n,t,f in cases]; out=[]
    for n,r in allrun(J,j):
        if isinstance(r,str): out.append((99,n,r.replace('\n',' ')[-160:])); continue
        bad={SN[k]:r[k] for k in WANT if k in r and r[k]!=WANT[k]}; out.append((len(bad),n,bad,sorted(k[:40] for k in r if k not in WANT and not k.startswith('??_7') and 'Copy' not in k and '$End' not in k)))
    for o in sorted(out,key=lambda x:(x[0],x[1])): print(*o)
