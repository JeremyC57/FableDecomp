import sys,os,re
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf4 import *
X='#define FABLE_RETAIL_SPEECH_EXIT_PASS33\n#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA\n'
REL='''template<> FABLE_FORCEINLINE CCountedPointer<CScriptThing>::~CCountedPointer()
{
    if (Info) { --Info->RefCount; if (Info->RefCount == 0) { Info->DeleteFunc(Info->Data); delete Info; } }
    Data = 0; Info = 0;
}
'''
if __name__=='__main__':
    print('retail         [1003] ....CCC...aaaaaaaa..dbdb......CT.........S.TT  (order by address)')
    J=[]
    for k,(a,b) in {'X':(A+D+O+X,''),'fX':(A+O+X,FC),'spec':(A+O,REL+FC),'speci':(A+O,REL+FC.replace('FABLE_FORCEINLINE','inline'))}.items():
        t=HEAD%(a,b+SP(0))
        for v in (6,8): J.append(('u6_%s_v%d'%(k,v),'#define BUD\n'+ret(t),P+['/d2vol%d'%v],[]))
        J.append(('u6_%s_L8'%k,'#define BUD\n'+loop(t),P+['/d2vol8'],[]))
        J.append(('u6_%s_P'%k,ret(t),'/O2 /Oy /W3'.split(),[]))
    goc(J)
