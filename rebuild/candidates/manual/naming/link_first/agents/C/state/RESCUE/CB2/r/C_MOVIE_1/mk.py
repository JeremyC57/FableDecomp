# mk.py : units -> e/ROW.cpp (form W of $S/tmp1/mv: budget inliner, one-member movie scope)
import re
R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_MOVIE_1/'; P='/tmp/claude-0/s/912842151751/scratchpad/tmp1/mv/p/'; M='CScriptGameResourceObjectMovieBase'
exec(open(R+'heads.py').read())
for a in HD:
    t=open(P+a+'.cpp').read(); b=t[t.index('\nvoid NScript::')+1:]
    b=re.sub(r'\bspeech_movie\b(?!\.movie)','speech.movie',re.sub(r'(?m)^(\s*)%s speech_movie;'%M,r'\1struct SpeechMovie { %s movie; } speech;'%M,b))
    if a=='00df4be0':
        P0='#ifdef _MSC_VER\n#pragma inline_depth(0)\n#endif\n'; P1='#ifdef _MSC_VER\n#pragma inline_depth()\n#endif\n'
        o='        if (IsActiveThreadTerminating()) return _Fail_Val.Return();\n    }\n    if (IsActiveThreadTerminating()) return _Fail_Val.Return();\n    {'; assert b.count(o)==1
        b=b.replace(o,'        if (IsActiveThreadTerminating())\n'+P0+'            return;\n'+P1+'    }\n    if (IsActiveThreadTerminating())\n'+P0+'        return;\n'+P1+'    {')
    h,sw,inc,mid=HD[a]
    x=h.strip()+'\n#ifdef _MSC_VER\n#pragma optimize("g", on)\n#endif\n#include "fable_compiler.h"\n'+''.join('#define FABLE_RETAIL_%s\n'%s for s in sw.split())+''.join('#include "%s"\n'%i for i in inc.split())+mid+'\n'+b
    open(R+'e/%s.cpp'%a,'w').write(x)
