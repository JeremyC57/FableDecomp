import sys,os,re
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf2 import *
import struct
from cmpcalls import body
K=[('??1CScriptThing','T'),('??1?$CCountedPointer@VCScriptThing','r'),('??1CBaseClass','b'),('??0?$CCountedPointer','p'),('??0CPredicateBase','P'),('??0CScriptThing','C'),('??1CScriptGame','S'),('??1CIsThing','a'),('??1?$CPred','A'),('??3','d'),('??0CScriptGame','M')]
def seq(o):
    r=''
    for x in body(o,'?Main@CUndeadFellow'):
        r+=next((c for p,c in K if x.startswith(p)),'.')
    return r
def goc(jobs):
    for n,r in allrun(jobs,4):
        if isinstance(r,str): print(n,'ERR',r[-200:]); continue
        print('%-14s'%n,[v for a,v in r.items() if '?Main@CUndeadFellow' in a],seq(T0+'/o/'+n+'/x.obj'))
T0=os.environ['S']+'/tmp1/mv'
if __name__=='__main__':
    print('retail         [1003] ....CCC...aaaaaaaa..dbdb......CT.........S.TT  (order by address)')
    J=[]
    for k,t in T.items():
        for v in (6,7,8,12):
            J.append(('u3_%s_v%d'%(k,v),'#define BUD\n'+t,P+['/d2vol%d'%v],[]))
            J.append(('u3_%sR_v%d'%(k,v),'#define BUD\n'+rets(t),P+['/d2vol%d'%v],[]))
            J.append(('u3_%sB_v%d'%(k,v),'#define BUD\n'+brace(t),P+['/d2vol%d'%v],[]))
    goc(J)
