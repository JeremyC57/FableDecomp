// CTCTavernGameCoinBase::EnterGame() -- tavern-game EnterGame, then create the three arrow pieces from the coin def's arrow model
// Leaf: ?EnterGame@CTCTavernGameCoinBase@@UAEXXZ
// Retail: Fable.exe @ 0x008EF390, 105 bytes.
// Callees: CTCTavernGame::EnterGame() 0x005EC0F0 (non-virtual base call); the owner's def holder (CThing+0x70) lookup
//          0x008F00F0 (CDefPointer<const CTavernGameCoinBaseDef> by out pointer; the inlined form of the forwarder that
//          0x005EA000 is for the tavern-game def); CTCTavernGame::CreateGamePiece(long) 0x005EA9B0 (x3); the def's
//          virtual slot 1 when its count reaches 0.
// Layout: retail CTCTavernGameCoinBase = Ego_r.pdb minus 0x18: Arrow +0xf0, Arrow1 +0xf4, Arrow2 +0xf8 (PDB +0x108..);
//         CTavernGameCoinBaseDef::ArrowDefIndex +0x40 (PDB offset holds).
// Shape: the def getter is an inline member through ParentThing->+0x70; the taken def is copied out of the escaped out
//        slot once into a holder (edi) whose dtor releases it (`dec [edi+4] ; jne`, no null test).
// Name fix (PLAN3 S2_SUBDEF): the callee 0x008F00F0 is Ego_r.pdb / FableWin.pdb ??$GetSubDef@VCTavernGameCoinBaseDef@@@CDefClassBase@@QBE_NPAV?$CDefPointer@$$CBVCTavernGameCoinBaseDef@@@@@Z
//   (was the row-local ?GetDef@CThingDefHolder@@QAEXPAUCDefPointer@@@Z with a same-TU stand-in body). The def side moves onto the shared headers with the witness
//   0x008EF520's opt-ins: engine/CTavernGameCoinBaseDef.h (FABLE_RETAIL_COIN_UPDATE_PASS27; ArrowDefIndex +0x40), engine/CDefPointer.h and the visible out-of-line body (the witness's `template<> inline` explicit specialization, token for token), which keeps the def in a
//   register as the stand-in did. Its pick-any COMDAT is object-identical to the home 0x008F00F0's and the witness's. The rest of the landed
//   model is unchanged, except the +0x70 word, now typed as the shared def pointer (the stand-in notes above describe the HEAD text).
// Account C (2026-12-27): the local CThing, CTCTavernGame and CTCTavernGameCoinBase are gone; the classes come from engine/CTCTavernGame.h and engine/CTCTavernGameCoinBase.h.
//   The base call has the PDB name ?EnterGame@CTCTavernGame@@UAEXXZ (virtual, slot 29); it was the row's own EnterGameBase.
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_COIN_UPDATE_PASS27
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#include "fable_string.h"
#include "engine/CDefPointer.h"
#include "engine/CTavernGameCoinBaseDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCTavernGameCoinBase.h"

// The witness 0x008EF520's explicit specialization, token for token (its pick-any COMDAT is object-identical to the home 0x008F00F0's).
template<> inline bool CDefClassBase::GetSubDef<CTavernGameCoinBaseDef>(CDefPointer<const CTavernGameCoinBaseDef>* out) const
{
    const CSubDefInfo* info;
    {
        CCharString name("CTavernGameCoinBaseDef", -1);
        info = GetPSubDefInfo(name);
    }
    if (info) {
        CDefPointer<const CTavernGameCoinBaseDef> result(PDefManager->GetPDefFromGlobalIndex(info->DefIndex));
        *out = result;
        return true;
    }
    return false;
}

void CTCTavernGameCoinBase::EnterGame()
{
    CTCTavernGame::EnterGame();
    CDefPointer<const CTavernGameCoinBaseDef> def;
    ParentThing->PeekBaseDef().GetSubDef(&def);
    Arrow = CreateGamePiece(def->ArrowDefIndex);
    Arrow1 = CreateGamePiece(def->ArrowDefIndex);
    Arrow2 = CreateGamePiece(def->ArrowDefIndex);
}