// Leaf: ?RemoveAllQuestInfoElements@CGameScriptInterface@@UBEXXZ
// Switch route (NF318, 2026-11-23): defined on the real class of engine/CGameScriptInterface.h under its class-model switch FABLE_RETAIL_NSCRIPT (was the flattened
//   free stand-in ?CGameScriptInterface_RemoveAllQuestInfoElements@@YIXPAX@Z); the retail RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) names this PDB member here.
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"   // switch route: the real class model
// Naming (NF481 gen): 0x00647319 ?Clear@CDrawQuestInfo@NPlayerGui@@QAEXXZ (was ?QuestMgr_RemoveAll@@YIXPAUQuestMgr@@@Z, MEMBER)
namespace NPlayerGui { class CDrawQuestInfo { public: void Clear(void); }; }  /* NF481: PDB declaration (bodiless, r3) */

#include "engine/CCountedPointer.h"
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_QUEST_DRAW
#include "engine/CPlayerGui.h"   // Get() reads CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass 0x013B8790 (Ego_r.pdb, FableWin.pdb)

void CGameScriptInterface::RemoveAllQuestInfoElements() const
{
    CPlayerGui::Get().GetQuestInfo().Clear();
}