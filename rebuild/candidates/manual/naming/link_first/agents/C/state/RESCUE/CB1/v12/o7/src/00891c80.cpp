// CGameScriptInterface::UpdateMiniGameInfoBar(float) const -- set the bar of the mini-game box
// Leaf: ?UpdateMiniGameInfoBar@CGameScriptInterface@@UBEXM@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00891C80, slot 343 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_GETQUESTINFO
#define FABLE_RETAIL_CDRAWQUESTINFO_ORACLESYMBOLS
#define FABLE_RETAIL_CDRAWQUESTINFO_UPDATEMINIGAME
#include "engine/CGameScriptInterface.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawQuestInfo.h"

void CGameScriptInterface::UpdateMiniGameInfoBar(float percentage) const
{
    CPlayerGui::Get().GetQuestInfo().UpdateMiniGame(percentage, 0, 0);
}
