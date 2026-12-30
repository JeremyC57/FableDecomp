N='SCRATCH/lanes/CB3/nc6/'
D=lambda s:''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
open(N+'hdr.py','a').write("""T='''    unsigned char       BoxHandles[0xc];                     // +0x50 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char       BetHandles[0xc];                     // +0x5c vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char       MoneyHandles[0xc];                   // +0x68 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
    unsigned char       WinningsHandles[0xc];                // +0x74 vector<CEnginePrimitiveHandle,std::allocator<CEnginePrimitiveHandle>_>
'''
U='''    unsigned char       UIComponents[0xc];                   // +0x0c vector<NUISystem::CComponent_*,std::allocator<NUISystem::CComponent_*>_>
'''
G='''#ifdef FABLE_RETAIL_CTCTAVERNGAME_DRAW_PASS27
    CArray<CEnginePrimitiveHandle> Handles;
'''
C='''#ifndef FABLE_ENGINE_CTCTAVERNGAME_H
'''
go('CTCTavernGame.h',[(U,'''#ifdef FABLE_RETAIL_CTCTAVERNGAME_VECTORS
    // Opt-in (row 0x005EC8A0, the constructor): the six vectors with their Ego_r.pdb types, in STLport's 12 bytes. No layout change. The includer has
    // stlport/fable_containers.h and engine/CEnginePrimitiveHandle.h before; not with FABLE_RETAIL_CTCTAVERNGAME_DRAW_PASS27.
    std::vector<NUISystem::CComponent*> UIComponents;        // +0x0c
#else
'''+U+'#endif\\n'),(G,'''#ifdef FABLE_RETAIL_CTCTAVERNGAME_VECTORS
    std::vector<CEnginePrimitiveHandle> Handles;             // +0x44
#elif defined(FABLE_RETAIL_CTCTAVERNGAME_DRAW_PASS27)
    CArray<CEnginePrimitiveHandle> Handles;
'''),(T,'''#ifdef FABLE_RETAIL_CTCTAVERNGAME_VECTORS
    std::vector<CEnginePrimitiveHandle> BoxHandles;          // +0x50
    std::vector<CEnginePrimitiveHandle> BetHandles;          // +0x5c
    std::vector<CEnginePrimitiveHandle> MoneyHandles;        // +0x68
    std::vector<CEnginePrimitiveHandle> WinningsHandles;     // +0x74
#else
'''+T+'#endif\\n')])
""")
t=open(N+'k/005ec8a0.cpp').read();h=t[:t.index('#define FABLE_RETAIL_CTCBASE')];b=t[t.index('CTCTavernGame::CTCTavernGame(CThing& thing)'):]
open(N+'t/005ec8a0.cpp','w').write(h+D('CTCBASE CTHING CCHARSTRING CWIDESTRING CCLASS DEF_CLASS_BASE STLP_VECTOR_RESIZE_ONE_DECL CENGINEPERSISTENTPRIMITIVEBASE CINTELLIGENTPOINTER TRESPASSER_CREATURE_POINTER_OWNER_PASS32 CTCTAVERNGAME CTCTAVERNGAME_VECTORS')+'''#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CEnginePrimitiveHandle.h"
namespace NUISystem { class CComponent; }
#include "engine/CTCTavernGame.h"

'''+b.rstrip()+'\n')
t=open(N+'x7.py').read().replace("'#include \"engine/CTextureReplacementDef.h\"\\n#include","'namespace NGraphicAppearance { class CPrimitive; }\\n#include \"engine/CTextureReplacementDef.h\"\\n#include")
open(N+'x7.py','w').write(t)
