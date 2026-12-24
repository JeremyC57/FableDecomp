"""classfix.py: thunk and ??_G rows without a strong scaffold. M: constructor forced inline + MakeOne (Fable.exe's ??_G calls the destructor); D: destructor forced inline + DestroyOne."""
import os,re
D=os.environ['L']+'/v12/ui/src/'
rd=lambda a:open(D+a+'.cpp',encoding='latin-1').read()
def wr(a,s): open(D+a+'.cpp','w',encoding='latin-1',newline='').write(s)
N='\nnamespace NUISystem {\n'
def head(s): return s[:re.search(r'(?m)^#(define|include|pragma)',s).start()]
def pre(s): return s[re.search(r'(?m)^#(define|include|pragma)',s).start():s.index(N)+1]
def fci(p): return p if '"fable_compiler.h"' in p else p.replace('#include','#include "fable_compiler.h"\n#include',1)
def body(s,c,w):
    t=s[s.index(N)+len(N):]; m=re.search(r'(?m)^(?:inline |FABLE_FORCEINLINE )?%s::%s%s\('%(c,w,c),t); t=t[m.start():]; t=t[:t.index('\n}')+2]; return re.sub(r'^(inline |FABLE_FORCEINLINE )','',t)
def extra(s): return ''.join(re.findall(r'(?ms)^inline (?!C\w+::~).*?^}\n\n?',s[s.index(N)+len(N):]))
M={'CIconText':('00542330','00543b30 00543b40 00543c70'),'CSpellContainer':('00545720','00546080 00546090'),'CFrontEndScreen':('0054e3d0','0054e560 0054e570'),'CTable':('005517e0','00553fd0 00553fe0 005540d0'),
 'CScrollableList':('00555180','005562d0 005562e0'),'CScrollBarOutside':('00559360','005595a0 005595b0'),'CScrollBar':('00559830','0055a380 0055a390 0055a3a0'),'CDraggable':('0055a9c0','0055ac50 0055ac60')}
for c,(k,R) in M.items():
    q=rd(k); H=k.upper()
    for a in R.split():
        s=rd(a); wr(a,head(s)+fci(pre(q))+'''namespace NUISystem {
%s// Scaffolding: MakeOne constructs one object, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The constructor
// (0x%s) is forced inline, so its copy here is pick-any and equal to its home; the destructor is only declared.
FABLE_FORCEINLINE %s

namespace {
%s* MakeOne(long def)
{
    return new %s(def);
}
}
}
'''%(extra(q),H,body(q,c,''),c,c))
G={'CDynamicList':('00541870','00541850 00541860'),'CParticleEffect':('005440b0','00544090 005440a0'),'CComponentContainer':('005465d0','005465b0 005465c0'),'CZoomingComponent':('00546c20','00546c00 00546c10'),
 'CTextContainer':('00546f00','00546ee0 00546ef0'),'CScrollingComponent':('00547260','00547240 00547250'),'CSwappingStateComponent':('00547ab0','00547980 00547990'),'CListArrow':('0054c360','0054c340 0054c350'),
 'CKeyRedefiner':('00558b30','00558b10 00558b20'),'CDraggableInto':('00559040','00559020 00559030'),'CMouseCursor':('0055c8d0','')}
for c,(k,R) in G.items():
    q=rd(k); P=fci(pre(q)); 
    try: b='FABLE_FORCEINLINE '+body(q,c,'~')+'\n\n'
    except AttributeError: b=''; P=pre(q); print(c,'destructor in the header')
    for a in [k]+R.split():
        s=rd(a); wr(a,head(s)+P+'''namespace NUISystem {
%s// Scaffolding: DestroyOne destroys one object by name, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The destructor is
// inline here and gives no strong copy.
namespace {
void DestroyOne(%s* component)
{
    component->%s::~%s();
}
}
}
'''%(b,c,c,c))
for a in '00550d50 005517e0 00553fd0 00553fe0 005540d0'.split():
    s=rd(a); s=s.replace('#define FABLE_RETAIL_CCOUNTEDPOINTER_NUISYSTEM_CCOMPONENT_SIZE_BODIES\n','#define FABLE_RETAIL_COMPONENT_COUNTED_POINTER_OWNERS_PASS32\n').replace('#include "engine/NUISystem_CountedPointerSizeBodies.h"\n','')
    wr(a,s)
