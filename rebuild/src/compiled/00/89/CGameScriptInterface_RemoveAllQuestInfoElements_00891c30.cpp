// Leaf: ?RemoveAllQuestInfoElements@CGameScriptInterface@@UBEXXZ
// Switch route (NF318, 2026-11-23): defined on the real class of engine/CGameScriptInterface.h under its class-model switch FABLE_RETAIL_NSCRIPT (was the flattened
//   free stand-in ?CGameScriptInterface_RemoveAllQuestInfoElements@@YIXPAX@Z); the retail RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) names this PDB member here.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"   // switch route: the real class model
struct QuestMgr;
// Naming (NF481 gen): 0x00647319 ?Clear@CDrawQuestInfo@NPlayerGui@@QAEXXZ (was ?QuestMgr_RemoveAll@@YIXPAUQuestMgr@@@Z, MEMBER)
namespace NPlayerGui { class CDrawQuestInfo { public: void Clear(void); }; }  /* NF481: PDB declaration (bodiless, r3) */

struct GameObj;
extern GameObj* g_gameObj;

void CGameScriptInterface::RemoveAllQuestInfoElements() const
{
    reinterpret_cast<NPlayerGui::CDrawQuestInfo*>(*(QuestMgr**)((char*)g_gameObj + 0x1c8))->Clear();
}