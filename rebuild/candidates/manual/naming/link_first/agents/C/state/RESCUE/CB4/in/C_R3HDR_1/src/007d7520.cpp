// CTCTavernGameCardPairs::CTCTavernGameCardPairs(CThing& owner) -- constructor: card-base ctor, own vtable, target score from the def's last prize score, pairs state reset
// Leaf: ??0CTCTavernGameCardPairs@@QAE@AAVCThing@@@Z
// Retail: Fable.exe @ 0x007D7520, 113 bytes (`ret 4`; vtable 0x0126F6FC = CTCTavernGameCardPairs per rtti-vtables.tsv).
// Callees: CTCTavernGameCardBase::CTCTavernGameCardBase(CThing&) 0x008F1CD0; CTCTavernGame::GetDef(CDefPointer<const CTavernGameDef>*)
//          0x005EA000 (a forwarder: owner->+0x70 def lookup 0x005ED4A0); the def's virtual slot 1 when its count reaches 0.
// Layout (retail, below Ego_r.pdb): +0x98 a CTCTavernGame float filled from the def's last PrizeScores entry (retail
//          CTavernGameDef PrizeScores vector at +0x174, 8-byte {Score, Mult} entries, so `end()[-8]` = back().Score);
//          +0x300 GameType (PDB 0x320), +0x31c LastFramePointerMoved (PDB 0x33c), +0x328 PreviousDirection (PDB 0x348).
// Shape: the three stores follow the def read, so they are body assignments; the def pointer is released through an inline
//        ReleaseTemporary() with no null test (DecRef/GetRefCount on the ref-count base at +4).
// Naming (NF198, 2026-11-20, q11993): the CTCTavernGameCard* constructors take the PDB CThing& (Ego_r.pdb + FableWin.pdb
//   ??0CTCTavernGameCardBase@@QAE@AAVCThing@@@Z 0x008F1CD0, ??0CTCTavernGameCardSorting@@QAE@AAVCThing@@@Z 0x007D5AD0,
//   ??0CTCTavernGameCardPairs@@QAE@AAVCThing@@@Z 0x007D7520, ??0CTCTavernGameCardBlackjack@@QAE@AAVCThing@@@Z 0x007DB280); respelled in place
//   on the row's local models as one family with the three Alloc factories 0x004D5A11 / 0x004D5A44 / 0x004D5AAA (were CThing*; same bytes).
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTAVERNGAMEDEF_PRIZESCORES_VECTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_CTOR
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ENTERGAME
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_NEWROUND
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ENDROUND
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_QUITMIDGAME
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ECARDGAMETYPE_VALUES
#define FABLE_RETAIL_TAVERN_PAIRS_TEST_CONSTRUCTION
#define FABLE_RETAIL_TAVERN_PAIRS_RANDOM_PASS29
#define FABLE_RETAIL_CTCTAVERNGAMECARDPAIRS_CARDSMAINGAME
#define FABLE_RETAIL_CTCTAVERNGAMECARDPAIRS_ROUND_OVERRIDES
#define FABLE_RETAIL_CTCTAVERNGAMECARDPAIRS_CTOR
#include "engine/CTCTavernGameCardPairs.h"
#include "engine/CTavernGameDef.h"

CTCTavernGameCardPairs::CTCTavernGameCardPairs(CThing& owner)
    : CTCTavernGameCardBase(owner)
{
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    TargetTime = def->PrizeScores.back().Score;
    GameType = ECGT_ROUND_LIMIT;
    LastFramePointerMoved = 0;
    PreviousDirection = 0;
}
