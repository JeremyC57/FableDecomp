// CTCTavernGameCoinGolf::CTCTavernGameCoinGolf(CThing& owner) -- constructor: tavern-game ctor, the inlined coin-base members (coin vector, held coin, arrow) zeroed, own vtable, target round = the def's last prize score
// Leaf: ??0CTCTavernGameCoinGolf@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CTCTavernGameCoinGolf@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCTavernGameCoinGolf@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Retail: Fable.exe @ 0x007D49E0, 122 bytes (`ret 4`). Vtable store 0x0126F49C = CTCTavernGameCoinGolf (rtti-vtables.tsv);
//         byte-identical to the CTCTavernGameShoveHaPenny ctor 0x007D09C0 apart from the vtable.
// Callees: CTCTavernGame::CTCTavernGame(CThing&) 0x005EC8A0; CTCTavernGame::GetDef(CDefPointer*) 0x005EA000;
//          _ftol 0x00BFEA70; the def's virtual slot 1 when its count reaches 0.
// Layout: retail CTCTavernGameCoinBase = Ego_r.pdb minus 0x18: Arrow +0xf0, Coins (12-byte vector) +0xfc, Held +0x108;
//         CTCTavernGame::TargetRound +0x9c (PDB +0xb8). Def: PrizeScores is a vector of the 0x30-byte CPrizeScoreDef,
//         its end pointer is at +0x178 and the last Score stands 8 bytes before the end.
// Shape: the constructor of CTCTavernGameCoinBase is inline (engine/CTCTavernGameCoinBase.h). It zeroes Coins and Held in its initialiser list and Arrow in its body; retail stores Arrow after Held. The store of
//        the base class's table is dead here and falls away. The function itself stands in Fable.exe at 0x007D21B0 (57 bytes, no caller), with the store of the table 0x0126F224.
//        The def pointer is released by the inline destructor of CDefPointer.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_CTCTAVERNGAME_GETDEF_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMEDEF_PRIZESCORES_VECTOR
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_POINTEE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_SHOVE_FRAME_PASS23
#define FABLE_RETAIL_CTCTAVERNGAMECOINBASE_CTOR_BODY   // the inline constructor of the base class
#include "engine/C3DVector.h"
#include "engine/CTavernGameDef.h"
#include "engine/CTCTavernGameCoinGolf.h"

CTCTavernGameCoinGolf::CTCTavernGameCoinGolf(CThing& owner)
    : CTCTavernGameCoinBase(owner)
{
    CDefPointer<const CTavernGameDef> def;
    GetDef(&def);
    TargetRound = (long)(def->PrizeScores.end() - 1)->Score;
}
