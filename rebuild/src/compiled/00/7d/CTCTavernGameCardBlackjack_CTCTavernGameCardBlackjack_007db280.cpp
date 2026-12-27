// CTCTavernGameCardBlackjack::CTCTavernGameCardBlackjack(CThing& owner) -- constructor: card-base constructor, own vtable, then three empty vectors: DealersCards, PlayersCards, Bets (+0x318, +0x324, +0x330)
// Leaf: ??0CTCTavernGameCardBlackjack@@QAE@AAVCThing@@@Z
// Retail: Fable.exe @ 0x007DB280, 81 bytes (`ret 4`; vtable 0x0126F8F4).
// Callees: CTCTavernGameCardBase::CTCTavernGameCardBase(owner) 0x008F1CD0.
// Shape: the vtable store comes BEFORE the nine register-zero stores, so the zeroed words are member objects with inline constructors (GOTCHAS wave 24i):
//        the vectors DealersCards (+0x318), PlayersCards (+0x324) and Bets (+0x330). +0x33C (the hand being scored, see HasGoneBust 0x007DA8B0) and the members
//        behind it are left uninitialised.
// Naming (NF198, 2026-11-20, q11993): the CTCTavernGameCard* constructors take the PDB CThing& (Ego_r.pdb + FableWin.pdb
//   ??0CTCTavernGameCardBase@@QAE@AAVCThing@@@Z 0x008F1CD0, ??0CTCTavernGameCardSorting@@QAE@AAVCThing@@@Z 0x007D5AD0,
//   ??0CTCTavernGameCardPairs@@QAE@AAVCThing@@@Z 0x007D7520, ??0CTCTavernGameCardBlackjack@@QAE@AAVCThing@@@Z 0x007DB280); one family with the
//   three Alloc factories 0x004D5A11 / 0x004D5A44 / 0x004D5AAA (were CThing*; same bytes).
// Account C (2026-12-27): the local CTCTavernGameCardBase, CTCTavernGameCardBlackjack and vector are gone; the classes come from the shared headers, and the object writes the
//   whole class table 0x0126F8F4 (62 slots).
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
#define FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_UPDATEHIGHLIGHTEDCARD
#define FABLE_RETAIL_BLACKJACK_DEALCARDS_PASS26
#define FABLE_RETAIL_BLACKJACK_SPLIT_PASS32
#define FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_SCORETEXT
#define FABLE_RETAIL_CTCTAVERNGAMECARDBLACKJACK_OVERRIDES
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCTavernGameCardBase.h"
#include "engine/CTCTavernGameCardBlackjack.h"

CTCTavernGameCardBlackjack::CTCTavernGameCardBlackjack(CThing& owner)
    : CTCTavernGameCardBase(owner)
{
}
