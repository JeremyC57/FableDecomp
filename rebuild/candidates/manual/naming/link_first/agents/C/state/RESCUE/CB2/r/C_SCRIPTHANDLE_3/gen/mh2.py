R='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_SCRIPTHANDLE_3/'
import sys
a=sys.argv[1]; G='#define FABLE_RETAIL_GRAVEYARD_SKELETON_MOVIE_CLEANUP_PASS31\n'
t=open(R+'e/%s.cpp'%a).read(); z=t.replace(G,'')
w=lambda k,x: open(R+'var/%s.%s.cpp'%(a,k),'w').write('//@ /O2 /Oy /W3\n'+x)
M='CScriptGameResourceObjectMovieBase'; f=z.index('#include "fable_string.h"'); c=z.index('#include "engine/%s.h"'%M)
H='namespace { void EmitMovieBaseDestructor(%s* movie) { movie->~%s(); } }\n'%(M,M)
P={'z':'','o':'CCOUNTEDPOINTER_ORIGINAL_COMPLETE_MEMBERS_PASS22','r':'CCOUNTEDPOINTER_RELEASEDATA','v':'CCOUNTEDPOINTER_VISIBLE_CALLED_DTOR','e':'PRISON_EVENT_PASS33','f':'CSCRIPTGAMERESOURCEOBJECTMOVIEBASE_FORCEINLINE_CTOR'}
def mk(k,s,sp):
    x=z[:f]+('#define FABLE_RETAIL_%s\n'%s if s else '')+z[f:c]+('class %s;\n'%M+sp if sp else '')+z[c:]
    i=x.index('\nvoid NScript::')+1; j=x.index('\n}\n',i)+3
    for d in ('','1','2','3'):
        for h in ('','h'):
            w(k+d+h,x[:i]+(H if h else '')+('#pragma inline_depth(%s)\n'%d if d else '')+x[i:j]+('#pragma inline_depth()\n' if d else '')+x[j:])
for k,s in P.items(): mk(k,s,'')
S=lambda b,q='inline ': 'template<> %sCCountedPointer<%s>::~CCountedPointer() { %s }\n'%(q,M,b)
mk('A','',S('if (Info && !--Info->RefCount) { Info->DeleteFunc(Info->Data); delete Info; } Data = 0; Info = 0;'))
mk('F','',S('if (Info) { --Info->RefCount; if (Info->RefCount == 0) { Info->DeleteFunc(Info->Data); delete Info; } } Data = 0; Info = 0;','FABLE_FORCEINLINE '))
mk('N','','template<class T> inline void ReleaseBlock(CCountedPointer<T>& p) { if (p.Info) { --p.Info->RefCount; if (p.Info->RefCount == 0) { p.Info->DeleteFunc(p.Info->Data); delete p.Info; } } p.Data = 0; p.Info = 0; }\n'+S('ReleaseBlock(*this);'))
