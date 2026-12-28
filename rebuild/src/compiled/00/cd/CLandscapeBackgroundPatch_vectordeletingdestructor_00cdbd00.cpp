// NScript::CQ_AmbushTradersScript::TeleportData::`scalar deleting destructor'(unsigned int)
// Leaf: ??_GTeleportData@CQ_AmbushTradersScript@NScript@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CDBD00, thiscall, `ret 4`; nothing in Fable.exe refers to it.
// Name: FableWin.pdb and Ego_d.pdb. Callee: TeleportData::~TeleportData 0x00CDBC50, out of line.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CQ_AMBUSHTRADERSSCRIPT_CONVOYMEMBER
#include "engine/CQ_AmbushTradersScript.h"
namespace {
// Fidelity: scaffolding, not retail: makes the compiler emit the deleting destructor.
void DeleteObject(NScript::CQ_AmbushTradersScript::TeleportData* object) { delete object; }
}
