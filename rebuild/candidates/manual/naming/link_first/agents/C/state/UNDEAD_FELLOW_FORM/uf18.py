import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf17 import *
if __name__=='__main__':
    J=[]
    FI=FC.replace('FABLE_FORCEINLINE','inline')
    for nm,f in (('i',FI),('f',FC)):
        sp=RS('CScriptThing')+RS(H)+f+AN+SP(0)
        J.append(('u18_%s_v8'%nm,'#define BUD\n'+ret(HEAD%(A+PD+CP,sp)),P+['/d2vol8'],[]))
        for e in (0,1,2):
            J.append(('u18_%s%d_v8'%(nm,e),'#define BUD\n'+ret(HEAD%(A+PD+CP,sp))+'\n#pragma inline_depth(%d)\n'%e,P+['/d2vol8'],[]))
    rep(J)
