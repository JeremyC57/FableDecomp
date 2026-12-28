import sys,os,re
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf4 import *
if __name__=='__main__':
    print('retail         [1003] ....CCC...aaaaaaaa..dbdb......CT.........S.TT  (order by address)')
    X='#define FABLE_RETAIL_SPEECH_EXIT_PASS33\n'; W='#define FABLE_RETAIL_WHITE_BALVERINE_SPAWN_PASS33\n'
    REL='template<> FABLE_FORCEINLINE CCountedPointer<CScriptThing>::~CCountedPointer() { ReleaseData(); }\n'
    J=[]
    for k,(a,b) in {'X':(A+D+O+X,''),'W':(A+D+O+W,''),'fX':(A+O+X,FC),'spec':(A+O,REL+FC)}.items():
        t=HEAD%(a,b+SP(0))
        for v in (6,8,12): J.append(('u5_%s_v%d'%(k,v),'#define BUD\n'+ret(t),P+['/d2vol%d'%v],[]))
        J.append(('u5_%s_L8'%k,'#define BUD\n'+loop(t),P+['/d2vol8'],[]))
    goc(J)
