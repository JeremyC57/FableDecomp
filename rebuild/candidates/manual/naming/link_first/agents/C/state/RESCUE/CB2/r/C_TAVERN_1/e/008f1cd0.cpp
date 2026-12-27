// CTCTavernGameCardBase::CTCTavernGameCardBase(CThing& thing) -- CTCTavernGame(&thing), empty card / pack / particle-effect vectors, no selected or highlighted card, no pointer object
// Leaf: ??0CTCTavernGameCardBase@@QAE@AAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008F1CD0, length 105 bytes (`ret 4`); stores vtable 0x01288294 (CTCTavernGameCardBase,
// rtti-vtables.tsv).
// Callees: CTCTavernGame::CTCTavernGame(CThing&) @ 0x005EC8A0.
// Layout (Ego_r.pdb CTCTavernGameCardBase 0x338, retail: CTCTavernGame is 0xF0 and every vector 12 bytes): GamePositionRHSet +0xF0,
// GamePositionPos +0x108, GamePositionActionPointIndex +0x114, MinX..MaxY +0x118..+0x124, Cards +0x128, Pack +0x134, Pointer +0x140,
// PointerScale +0x144, ParticleEffects +0x148, Counter +0x154, RoundFinished +0x158, Times[52] +0x15C, BestTimes[52] +0x22C, NumCards +0x2FC,
// GameType +0x300, CardOrder +0x304, SelectedCard +0x308, HighlightedCard +0x30C, CurrentMovingCard +0x310.
// Shape: the three vectors (STLport) and the two card pointers in the init list, one zero register;
// PointerScale and Pointer are body assignments (stored last, PointerScale first).
// Naming (NF198, 2026-11-20, q11993): the CTCTavernGameCard* constructors take the PDB CThing& (Ego_r.pdb + FableWin.pdb
//   ??0CTCTavernGameCardBase@@QAE@AAVCThing@@@Z 0x008F1CD0, ??0CTCTavernGameCardSorting@@QAE@AAVCThing@@@Z 0x007D5AD0,
//   ??0CTCTavernGameCardPairs@@QAE@AAVCThing@@@Z 0x007D7520, ??0CTCTavernGameCardBlackjack@@QAE@AAVCThing@@@Z 0x007DB280); one family with the
//   three Alloc factories 0x004D5A11 / 0x004D5A44 / 0x004D5AAA (were CThing*; same bytes).
// Account C (2026-12-27): the local CTCTavernGameCardBase and vector are gone; the class comes from the shared header, and the object writes the whole class table
//   0x01288294 (62 slots; slots 22, 43, 45, 56 and 57 are _purecall).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_BLACKJACK_DEAL_PASS23
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ECARDGAMETYPE_VALUES
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ENTERGAME
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_NEWROUND
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ENDROUND
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_QUITMIDGAME
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_OVERRIDES
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_PURE
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCTavernGameCardBase.h"

CTCTavernGameCardBase::CTCTavernGameCardBase(CThing& thing)
    : CTCTavernGame(thing)
    , SelectedCard(0)
    , HighlightedCard(0)
{
    PointerScale = 0;
    Pointer = 0;
}