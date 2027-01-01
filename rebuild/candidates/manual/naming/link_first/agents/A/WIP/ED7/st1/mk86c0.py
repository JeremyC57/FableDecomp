import os,re,subprocess; K=os.path.dirname(os.path.abspath(__file__)); W=os.environ['W'].rstrip('/')+'/'; C='rebuild/src/compiled/00/8a/'
g=lambda f:subprocess.run(['git','show','HEAD:'+C+f],cwd=W,capture_output=True,check=True).stdout.decode()
a=g('CGameScriptInterface_GetAllCreaturesInAreaWithScriptName_008a86c0.cpp'); s=g('CGameScriptInterface_GetAllThingsWithScriptName_008a8570.cpp'); h=g('CThingSearchTools_GetAllThingsInRoughArea_008ad710.cpp')
head=a[:a.index('#include <string.h>')]; i=head.index('// Layout: models of'); j=head.index('// Opt: /O2')
head=head[:i]+'''// Port: CThingSearchTools with GetAllThingsInRoughArea, CThing, CThingAICreature, both filters, CCharString and the vectors come from their shared headers, as in the
//   sibling GetAllThingsWithScriptName 0x008A8570. Both searches are the headers' real bodies; they were stand-ins here that only wrote to the output vector.
// Shape: both corners start as copies of the centre and are moved out by r (x0 / y0 into copies, x1 / y1 added in place, the order of Fable.exe).
'''+head[j:]
defs=[x for x in h.split('\n') if x.startswith('#define')]
dd=[x for x in s.split('\n') if x.startswith('#define FABLE') and 'ALLTHINGSBODY' not in x and 'NSCRIPT' not in x and 'CWORLD' not in x]
D=list(dict.fromkeys(dd+defs+['#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL','#define FABLE_RETAIL_C2DBOXI_EXTEND']))
hi=[x for x in h.split('\n') if x.startswith('#include') or x=='class CTCMapwho;']
t=head+'''void __cdecl operator delete(void* p);                  // 0x00BFE9BC
extern "C" void __cdecl free(void* p);                  // 0x00BFEA14
'''+'\n'.join(D)+'''
#include "fable_compiler.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#include "engine/CCountedPointer.h"                    // CCountedPointer<T> retail model (PImp of CScriptThing)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
'''+'\n'.join(hi)+'''
#include "engine/CThingFilter_HasScriptName.h"
'''+s[s.index('#include "engine/CWorld.h"'):s.index('#include "engine/CGameScriptInterface.h"')]
b=a[a.index('#include "engine/CGameScriptInterface.h"'):].replace('CThingAICreaturePtrVector found;','std::vector<CThingAICreature*> found;').replace('for (CThingAICreature** it = found._M_start; it != found._M_finish; ++it)','for (std::vector<CThingAICreature*>::iterator it = found.begin(); it != found.end(); ++it)')
b=b.replace('    C2DBoxI box(centre, centre);\n    box.Expand(r);\n','    C2DCoordI tl(centre), br(centre);\n    tl.X -= r;\n    tl.Y -= r;\n    br.X += r;\n    br.Y += r;\n    C2DBoxI box(tl, br);\n')
o=K+'/st/'+C+'CGameScriptInterface_GetAllCreaturesInAreaWithScriptName_008a86c0.cpp'; os.makedirs(os.path.dirname(o),exist_ok=True); open(o,'w',newline='\n').write(t+b)
