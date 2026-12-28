import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf18 import *
# plain flags. The thing's copy stays declared only (called in the predicates); the by-value argument of the spawned function is expanded by a
# region round the statement instead: which of the two decides, the state of the statement or of the constructor?
if __name__=='__main__':
    J=[]
    def stm(t,n):
        m=re.search(r'\n    SetPredicate\([^\n]*\n',t); assert m
        return t[:m.start()]+'\n#pragma inline_depth(%d)'%n+m.group(0)+'#pragma inline_depth()\n'+t[m.end():]
    base=ret(HEAD%(A+D+PD+I,SP(0)))
    for n in (0,1,2,3): J.append(('u21_st%d'%n,stm(base,n),F0,[]))
    CT1=lambda n:'#pragma inline_depth(%d)\ninline NScript::CIsThingAlive::CIsThingAlive(const CScriptThing& thing) : Thing(thing) {}\n#pragma inline_depth()\n'%n
    for n in (1,2,3): J.append(('u21_ct%d'%n,ret(HEAD%(A0+D+PD+I,CT1(n)+SP(0))),F0,[]))
    for n in (1,2): J.append(('u21_cs%d'%n,stm(ret(HEAD%(A0+D+PD+I,CT1(n)+SP(0))),2),F0,[]))
    rep(J)
