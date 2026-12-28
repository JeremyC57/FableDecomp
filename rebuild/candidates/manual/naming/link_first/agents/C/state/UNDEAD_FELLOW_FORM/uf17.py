import sys,os,re,subprocess
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf16 import *
def RS(c,kw='FABLE_FORCEINLINE'): return '''template<> %s CCountedPointer<%s>::~CCountedPointer()
{
    if (Info) { --Info->RefCount; if (Info->RefCount == 0) { Info->DeleteFunc(Info->Data); delete Info; } }
    Data = 0; Info = 0;
}
'''%(kw,c)
H='CScriptGameResourceObjectScriptedThingBase'
CP='#define FABLE_RETAIL_CSPAWNEDFUNC1_CALL_PROCESS_PASS33\n'
if __name__=='__main__':
    J=[]
    sp=RS('CScriptThing')+RS(H)+AN+SP(0)
    for v in (8,12):
      for e in (0,1,2):
        J.append(('u17_s%d_v%d'%(e,v),'#define BUD\n'+ret(HEAD%(A+D+PD+CP,sp))+'\n#pragma inline_depth(%d)\n'%e,P+['/d2vol%d'%v],[]))
    # plain flags, same end states
    for e in (0,1): J.append(('u17_p%d'%e,ret(HEAD%(A0+D+PD+CP+CC+I,sp))+'\n#pragma inline_depth(%d)\n'%e,F0,[]))
    J.append(('u17_s_v8','#define BUD\n'+ret(HEAD%(A+D+PD+CP,sp)),P+['/d2vol8'],[]))
    rep(J)
