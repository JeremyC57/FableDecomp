import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p2 import *
TD='namespace NScript { typedef %s ZT2; typedef %s ZT3; }\n'%(T2,T3)
Q={'T':'void ZT(const CScriptThing& t) { CScriptThing a(t); }\n',
 'G':'NScript::CPredicateBase* ZG(const CScriptThing& t) { return new NScript::CIsThingAlive(t); }\n',
 'C':'NScript::CPredicateBase* ZC(const NScript::CIsThingAlive& t) { return new NScript::CIsThingAlive(t); }\n',
 'D':'void ZD(const CScriptThing& t) { NScript::CIsThingAlive a(t); }\n',
 '2':'NScript::CPredicateBase* Z2(const NScript::ZT2& t) { return new NScript::ZT2(t); }\n',
 'E':'void ZE(const NScript::ZT2& t) { NScript::ZT2 a(t); }\n',
 '3':'NScript::CPredicateBase* Z3(const NScript::ZT3& t) { return new NScript::ZT3(t); }\n',
 'F':'void ZF(const NScript::ZT3& t) { NScript::ZT3 a(t); }\n'}
def inl_(s):
    import re as r
    m=r.match(r'(.*?) (Z\w)\((.*?)\)',s); return 'inline '+s+'void* Zr%s() { %s (*p)(%s) = &%s; return (void*)p; }\n'%(m.group(2),m.group(1),m.group(3),m.group(2))
def g(seq,late=0,ne=0,inl=0,a=A):
    b=TD+''.join(inl_(Q[c]) if inl else Q[c] for c in seq)
    return t(SA,LT+IA,'' if late else b,b if late else '',ne,a)
if __name__=='__main__':
    J=[]
    for q in sys.argv[2].split(','):
        for m in sys.argv[1].split(','):
            J.append(('%s_%s'%(q,m),A,g(q,'l' in m,'n' in m,'i' in m),F0))
    rep(J)
