// CTCTavernGameSpotTheAddition::DrawBetAndMoney(...) -- the CTCTavernGame version
// Leaf: ?DrawBetAndMoney@CTCTavernGameSpotTheAddition@@UAEXABVCEnginePrimitivePrepareInfo@@MMMMMM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007D7C30, thiscall.
// Identity: slot 50 of the class's retail RTTI vftable 0x0126F814; Ego_r.pdb and FableWin.pdb both list the method, and the class tables of both
//   donors hold it at the matching slot. The body has byte-identical twins elsewhere; the slot separates them.
// Callee: CTCTavernGame::DrawBetAndMoney 0x005EA400 (tail jump). The PDBs name no float parameter.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CTCTAVERNGAME
#define FABLE_RETAIL_C3DVECTOR_PACKED
#include "engine/CTCTavernGameSpotTheAddition.h"

void CTCTavernGameSpotTheAddition::DrawBetAndMoney(const CEnginePrimitivePrepareInfo& info, float a, float b, float c, float d, float e, float f)
{
    CTCTavernGame::DrawBetAndMoney(info, a, b, c, d, e, f);
}
