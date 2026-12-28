import os,sys; sys.path.insert(0,os.environ['S']+'/tmp1/pr')
from u2 import *
IA='inline NScript::CIsThingAlive::~CIsThingAlive() { }\n'
def ia(t): return t.replace('#include "engine/CPersonalScript_EmptyScript.h"\n','#include "engine/CPersonalScript_EmptyScript.h"\n'+IA)
if __name__=='__main__':
    J=[]
    for f in (0,1):
        J.append(('w_s8_f%d'%f,'00ef87d0',ia(mk(0,f,1,0,'',1)),F8))
        for n in (1,2,3):
            for e,k in (('',''),(E2,'E')):
                J.append(('w_i_n%df%d%s'%(n,f,k),'00ef87d0',ia(mk2(n,f,0,e)),F0)); J.append(('w_i8_n%df%d%s'%(n,f,k),'00ef87d0',ia(mk2(n,f,1,e)),F8))
    rep(J)
