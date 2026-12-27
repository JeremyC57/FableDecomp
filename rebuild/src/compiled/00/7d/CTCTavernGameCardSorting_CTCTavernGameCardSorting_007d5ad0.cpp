// CTCTavernGameCardSorting::CTCTavernGameCardSorting(CThing& owner) -- constructor: card-base ctor, own vtable, per-card time limits 2,4,..,104 s and cleared best times, round targets, target time from the def's last prize score
// Leaf: ??0CTCTavernGameCardSorting@@QAE@AAVCThing@@@Z
// Retail: Fable.exe @ 0x007D5AD0, 150 bytes (`ret 4`; vtable 0x0126F5B4 = CTCTavernGameCardSorting per rtti-vtables.tsv).
// Callees: CTCTavernGameCardBase::CTCTavernGameCardBase(CThing*) 0x008F1CD0; CTCTavernGame::GetTavernGameDef(CDefPointer*)
//          0x005EA000; the def's virtual slot 1 when its count reaches 0.
// Layout (retail, below Ego_r.pdb): CTCTavernGame::TargetTime +0x98 (PDB +0xb4); CTCTavernGameCardBase::Times[52] +0x15c,
//          BestTimes[52] +0x22c (PDB +0x180/+0x250); CTCTavernGameCardSorting::TimeLimitNumRoundsToWin +0x318,
//          TimeLimitBestNumRounds +0x31c (PDB +0x338/+0x33c). Def: PrizeScores vector (8-byte {Score, Mult}) end at +0x178.
// Shape: the loop counter is strength-reduced to 2*(i+1) and kept in the dead `owner` slot for the `fild`; the def pointer
//        released with no null test through the def's inline ReleaseTemporary().
// Naming (NF198, 2026-11-20, q11993): the CTCTavernGameCard* constructors take the PDB CThing& (Ego_r.pdb + FableWin.pdb
//   ??0CTCTavernGameCardBase@@QAE@AAVCThing@@@Z 0x008F1CD0, ??0CTCTavernGameCardSorting@@QAE@AAVCThing@@@Z 0x007D5AD0,
//   ??0CTCTavernGameCardPairs@@QAE@AAVCThing@@@Z 0x007D7520, ??0CTCTavernGameCardBlackjack@@QAE@AAVCThing@@@Z 0x007DB280); respelled in place
//   on the row's local models as one family with the three Alloc factories 0x004D5A11 / 0x004D5A44 / 0x004D5AAA (were CThing*; same bytes).
// Account C (2026-12-27): the local CTavernGameDef, CDefPointer, CTCTavernGameCardBase and CTCTavernGameCardSorting are gone; the classes come from the shared headers. Name:
//   ?GetDef@CTCTavernGame@@QAEXPAV?$CDefPointer@$$CBVCTavernGameDef@@@@@Z (Ego_r.pdb, Ego_d.pdb).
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
#define FABLE_RETAIL_CTAVERNGAMEDEF_PRIZESCORES_VECTOR
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_BLACKJACK_DEAL_PASS23
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ENTERGAME
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_NEWROUND
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_ENDROUND
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_QUITMIDGAME
#define FABLE_RETAIL_CTCTAVERNGAMECARDBASE_OVERRIDES
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTCTavernGameCardSorting.h"

CTCTavernGameCardSorting::CTCTavernGameCardSorting(CThing& owner)
    : CTCTavernGameCardBase(owner)
{
    for (long i = 0; i < 52; ++i) {
        Times[i] = (float)((i + 1) * 2);
        BestTimes[i] = 0.0f;
    }
    TimeLimitNumRoundsToWin = 1;
    TimeLimitBestNumRounds = 0;
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    TargetTime = def->PrizeScores.back().Score;
}