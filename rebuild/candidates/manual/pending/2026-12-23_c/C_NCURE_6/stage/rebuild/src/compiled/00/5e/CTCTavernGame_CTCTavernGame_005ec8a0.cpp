// CTCTavernGame::CTCTavernGame(CThing& thing) -- the tavern-game component: CTCBase(thing), empty UI-component and primitive-handle vectors, null fonts and game master, cleared target and bet timers, five-slot bet / money / winnings handle vectors
// Leaf: ??0CTCTavernGame@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005EC8A0, 217 bytes (`ret 4`); stores vtable 0x012560BC (CTCTavernGame,
// rtti-vtables.tsv). Ego_r.pdb (and FableWin.pdb) `??0CTCTavernGame@@QAE@AAVCThing@@@Z` takes a CThing&;
// since 2026-12-23 this row and its four callers carry that spelling (they wrote CThing* before; the code is the same).
// Callees: CTCBase::CTCBase(CThing&) 0x00686800 (Ego_r.pdb spelling; 92 landed callers write CThing*); CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10 (then the
//          CIntelligentPointer<CThingAICreature> vtable 0x0123E7E0); vector<CEnginePrimitiveHandle>::Resize(long)
//          0x00443F90 (x3, five handles each). Data: the 0.0 double pool constant 0x0122ED70.
// Layout (retail, engine/CTCTavernGame.h: every STLport vector is 12 bytes): UIComponents +0x0c, LastRenderTime +0x18, Handles +0x44, BoxHandles
//         +0x50, BetHandles +0x5c, MoneyHandles +0x68, WinningsHandles +0x74, PScoreFont/PTargetFont/PStatsFont
//         +0x80/+0x88/+0x90, TargetTime +0x98, TargetRound +0x9c, PGameMaster +0xd0, FrameBetWasLastChanged +0xdc,
//         FrameBetChangeStarted +0xe0, HasPrizeBeenGiven +0xe9; the class is 0xf0 bytes (8-aligned by the double).
// Shape: the vectors (STLport _Vector_base + _STLP_alloc_proxy model), the double, the counted pointers and the
//        intelligent pointer are the initialiser list (one shared zero register; the 0.0 load hoisted above the vtable
//        store); the five scalar clears and the three Resize calls are the constructor body, in source order (the
//        vector addresses of the first two Resize calls are formed early in edi/ebp).
// Naming (NF160, 2026-11-20, q6213): the local CHandleVector stand-in replaced by the shared STLport 4.6 std::vector<CEnginePrimitiveHandle>
//   (stlport/fable_containers.h, FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL; the landed 0x0064E1E4 / 0x0064ED06 recipe), so its Resize call binds
//   0x00443F90 as ?resize@?$vector@VCEnginePrimitiveHandle@@V?$allocator@VCEnginePrimitiveHandle@@@std@@@std@@QAEXI@Z (STLport one-argument
//   resize; the self row and 29 landed callers bind it).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_ONE_DECL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_VECTORS
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CEnginePrimitiveHandle.h"
namespace NUISystem { class CComponent; }
#include "engine/CTCTavernGame.h"

CTCTavernGame::CTCTavernGame(CThing& thing)
    : CTCBase(thing)
    , LastRenderTime(0.0)
{
    TargetTime = 0;
    TargetRound = 0;
    HasPrizeBeenGiven = false;
    FrameBetWasLastChanged = 0;
    FrameBetChangeStarted = 0;
    BetHandles.resize(5);
    MoneyHandles.resize(5);
    WinningsHandles.resize(5);
}
