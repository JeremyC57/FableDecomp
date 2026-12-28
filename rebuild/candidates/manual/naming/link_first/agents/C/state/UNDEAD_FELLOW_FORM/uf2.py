import sys,os
sys.path.insert(0,os.environ['S']+'/tmp1/mv')
from uf1 import *
P='/O2 /Oy /W3 /Og-'.split()
O='#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTSCRIPTEDTHINGBASE_OUTOFLINE_DTOR\n'
F='#define FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33\n'
C='#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\n'; E='\n#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n'
def rets(t):   # inline_depth(0) round the returns after the scripting wait and the closing brace
    a,b=t.split('    while (!Game.StartScriptingEntity',1); b=b.replace('if (IsActiveThreadTerminating()) return;','if (IsActiveThreadTerminating())\n'+C+'return;'+E); return a+'    while (!Game.StartScriptingEntity'+b
def brace(t):
    return t.replace('        Game.NewScriptFrame();\n    }\n}\n}\n','        Game.NewScriptFrame();\n    }\n'+C+'}'+E+'}\n')
FC='FABLE_FORCEINLINE CScriptThing::~CScriptThing() { }\ninline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) { }\n'
T={'o':HEAD%(A+D+O,''),'fo':HEAD%(A+O,FC)}
if __name__=='__main__':
    J=[]
    for k,t in T.items():
        for v in (4,6,8,12): J.append(('u2_%s_v%d'%(k,v),'#define BUD\n'+t,P+['/d2vol%d'%v],[]))
        for v in (6,8,12): J.append(('u2_%sr_v%d'%(k,v),'#define BUD\n'+brace(rets(t)),P+['/d2vol%d'%v],[]))
    go(J)
