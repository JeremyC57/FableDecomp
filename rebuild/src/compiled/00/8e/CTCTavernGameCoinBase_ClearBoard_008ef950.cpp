// CTCTavernGameCoinBase::ClearBoard() -- kills every owned coin thing that is still alive, then empties the coin list
// Leaf: ?ClearBoard@CTCTavernGameCoinBase@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EF950, 171 bytes (plain `ret`). Ego_r.pdb
// `?ClearBoard@CTCTavernGameCoinBase@@QAEXXZ`.
// Callees: CBaseIntelligentPointer::GetPItem() const 0x00A01B50 (x3 per coin); CThing::Kill(bool) 0x004C9B80 (true);
//          STLport __copy<Coin*>(first, last, result, const random_access_iterator_tag&, int*) 0x008F02E0 (`__fastcall`,
//          `ret 0Ch`; manifest "_Move<Coin*,Coin*>"); Coin's virtual destructor (slot 0, explicit call with flags 0) per
//          erased coin.
// Layout: retail CTCTavernGameCoinBase::Coins (vector<Coin>, 12 bytes) +0xfc (PDB +0x114; CTCTavernGame is 0xf0 bytes in
//         retail). Coin (Ego_r.pdb, 0x3c bytes): vptr, Owned +0x24, Thing (CIntelligentPointer<CThing>) at the odd offset
//         +0x25 (the pointer classes are `#pragma pack(1)`, Coin itself is not), Radius +0x30, Owner +0x34, Sound +0x38.
// Shape: the IS_THING_ALIVE idiom (GetPItem null test, then the dead bit of the re-fetched thing) before the Owned test,
//        a third GetPItem for the Kill; the shared ebx = 1 serves both the dead-bit mask and the `true` push; the clear is
//        the inline STLport `erase(begin(), end())`: `__copy(last, finish, first, tag, (int*)0)`, the range destroy, then
//        `finish = i` (as the landed CTCTavernGame::ClearBox 0x005EC5C0).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTCTAVERNGAME_GETGAMESTATE
#define FABLE_RETAIL_CGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTavernGameShoveHaPennyDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCTavernGame.h"
#include "engine/CTCTavernGameCoinBase.h"
#include "engine/CTCTavernGameShoveHaPenny.h"
#include "fable_game.h"
#include "engine/EGameAction.h"
#include "engine/Coin.h"


void CTCTavernGameCoinBase::ClearBoard()
{
    for (std::vector<Coin>::iterator coin = Coins.begin(); coin != Coins.end(); ++coin) {
        if (coin->Thing.Get() && !coin->Thing.Get()->IsDead() && coin->Owned)
            coin->Thing.Get()->Kill(true);
    }
    Coins.clear();
}
