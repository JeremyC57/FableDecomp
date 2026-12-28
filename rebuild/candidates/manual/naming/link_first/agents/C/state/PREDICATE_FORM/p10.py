import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from p7 import *
from p9 import pre
def big(n): return ' && '.join(['NScript::CIsThingAlive(t)']*n)
def chain(n,d):
    s='void ZSet(const NScript::CPredicateBase&);\n'
    s+='template<class T> void ZL0(const T& t) { ZSet(%s); }\n'%big(n)
    for i in range(1,d+1): s+='typedef void (*ZF)(const CScriptThing&);\n'*(i==1)+'template<class T> ZF ZL%d(const T& t) { return %s; }\n'%(i,'&ZL0<T>' if i==1 else 'ZL%d(t)'%(i-1))
    if d: s+='ZF ZRef2(const CScriptThing& t) { return ZL%d(t); }\n'%d
    else: s+='typedef void (*ZF)(const CScriptThing&);\nZF ZRef2() { return &ZL0<CScriptThing>; }\n'
    return s
if __name__=='__main__':
    J=[]
    for a,ns in (('00ef6fe0',(5,6)),('00ef6f40',(5,))):
        for n in ns:
            for d in (0,1,2):
                for x in ('','D'):
                    J.append(('10_%d_%d%s'%(n,d,x),a,pre(m(3,CT2),Q['G']+chain(n,d)+(Q['D'].replace('ZD','ZQ') if x else '')),F0))
    rep(J)
