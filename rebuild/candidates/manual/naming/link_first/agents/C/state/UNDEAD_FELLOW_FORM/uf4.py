import sys,os,re
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf3 import *
def SP(n): return '''#pragma inline_depth(%d)
template<> FABLE_FORCEINLINE CSpawnedFunc1<NScript::CPersonalScript_EmptyScript,CScriptThing>::CSpawnedFunc1(
    const CCharString& name, unsigned long id, NScript::CPersonalScript_EmptyScript* pclass,
    void (NScript::CPersonalScript_EmptyScript::*func)(CScriptThing), CScriptThing par1)
    : CSpawnedFuncBase(name,id), Func(func), PClass(pclass), Par1(par1) {}
#pragma inline_depth()
'''%n
def ret(t): return rets(t).replace('        Game.NewScriptFrame();\n    }\n}\n}\n','        Game.NewScriptFrame();\n    }\n'+C+'    return;'+E+'}\n}\n')
def loop(t): return rets(t.replace('    if (IsActiveThreadTerminating()) return;\n    while (!IsActiveThreadTerminating()) {','    if (IsActiveThreadTerminating()) return;\n    while (true) {\n        if (IsActiveThreadTerminating()) return;'))
if __name__=='__main__':
    print('retail         [1003] ....CCC...aaaaaaaa..dbdb......CT.........S.TT  (order by address)')
    J=[]
    for k,(a,b) in {'o':(A+D+O,''),'f':(A+O,FC)}.items():
      for d in (0,1):
        t=HEAD%(a,b+SP(d))
        for v in (6,7,8,9,12):
            J.append(('u4_%s%dR_v%d'%(k,d,v),'#define BUD\n'+ret(t),P+['/d2vol%d'%v],[]))
            J.append(('u4_%s%dL_v%d'%(k,d,v),'#define BUD\n'+loop(t),P+['/d2vol%d'%v],[]))
    goc(J)
