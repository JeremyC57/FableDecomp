import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/'
MF='#define FABLE_RETAIL_CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR\n'
for a in ('00d29db0','00d2a180'):
    t=open(R+'e/%s.cpp'%a).read(); i=t.index('#include "fable_string.h"'); t=t[:i]+MF+t[i:]
    w=lambda k,x,f='': open(R+'var/%s.%s.cpp'%(a,k),'w').write('//@ /O2 /Oy /W3'+f+'\n'+x)
    for T in (76,80,90,110,150,200): w('t%d'%T,t,' /d2inlT%d'%T)
    TT='if (IsActiveThreadTerminating()) return _Fail_Val.Return();'
    w('n',t.replace('GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31','X_NONE'))
    w('b',t.replace(' _Fail_Val.Return()','').replace('    TRetVoid _Fail_Val;\n',''))
    # movie block without its own braces: same scope as the map
    q=re.sub(r'\n( +)\{\n( +CScriptGameResourceObjectMovieBase speech_movie;.*?\n)\1\}\n',lambda m:'\n'+m[2],t,flags=re.S); w('s',q)
    # handle scope removed too
    if a=='00d29db0':
        w('g',t.replace('    if (ParentClass.SeenAbbey) return;\n    '+TT,'    if (!ParentClass.SeenAbbey) {\n    '+TT)[::-1].replace('}','}}',1)[::-1])
    w('r',t.replace(TT,'if (IsActiveThreadTerminating()) { return _Fail_Val.Return(); }').replace('while (!Game.StartScr','while (Game.StartScr').replace('(EScriptAIPriority)4)) {','(EScriptAIPriority)4) == false) {'))
