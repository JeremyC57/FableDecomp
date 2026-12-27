R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/'
import sys
a=sys.argv[1]; G='#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31\n'
t=open(R+'e/%s.cpp'%a).read(); assert G in t; z=t.replace(G,'')
i=z.index('\nvoid NScript::')+1; j=z.index('\n}\n',i)+3; own=z[i:j]
w=lambda k,x: open(R+'var/%s.%s.cpp'%(a,k),'w').write('//@ /O2 /Oy /W3\n'+x)
M='CScriptGameResourceObjectMovieBase'
B='{ if (Info) { --Info->RefCount; if (Info->RefCount == 0) { Info->DeleteFunc(Info->Data); delete Info; } } Data = 0; Info = 0; }\n'
hs={'0':'','h':'namespace { void EmitMovieBaseDestructor(%s* movie) { movie->~%s(); } }\n'%(M,M),'s':'namespace { inline void EmitMovieBaseDestructor(%s* movie) { movie->~%s(); } }\n'%(M,M),'q':'namespace { void EmitMovieBaseDestructor(%s* movie) { movie->%s::~%s(); } }\n'%(M,M,M)}
for h,H in hs.items():
    for n in '012345':
        w('a%s%s'%(h,n),z[:i]+H+'#pragma inline_depth(%s)\n'%n+own+'#pragma inline_depth()\n'+z[j:])
D='template<> CCountedPointer<%s>::~CCountedPointer();\n'%M; DI=D.replace('<> ','<> inline ')
A='template<> inline CCountedPointer<%s>::~CCountedPointer() '%M+B; AN=A.replace('inline ','')
c=z.index('#include "engine/CScriptGameResourceObjectMovieBase.h"')
fw='class %s;\n'%M
for k,d in (('p',D),('i',DI)):
    for h in '0h':
        for n in ' 012':
            o=own if n==' ' else '#pragma inline_depth(%s)\n'%n+own+'#pragma inline_depth()\n'
            w('b%s%s%s'%(k,h,n.replace(' ','_')),z[:c]+fw+d+z[c:i]+(hs[h] if h!='0' else '')+o+z[j:]+A)
            if h=='h': w('B%s%s'%(k,n.replace(' ','_')),z[:c]+fw+d+z[c:i]+o+z[j:]+A+hs['h'])
