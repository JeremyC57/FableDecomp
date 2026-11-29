// CPlayerGui::DrawBettingHUD() -- the betting HUD drawer's Draw (the forward through PDrawBettingHUD +0x210)
// Leaf: ?DrawBettingHUD@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437D00, 11 bytes (`mov ecx,[ecx+d] ; jmp`). Names: Ego_r.pdb / FableWin.pdb ?DrawBettingHUD@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z
//   (engine/CPlayerGui.h) and the callee 0x00649952 ?Draw@CDrawBettingHUD@NPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z (engine/NPlayerGui_CDrawBettingHUD.h).
// HP15 (2026-11-29, HP14 item 3 sub-shapes, RHP12-3): was the flat stand-in Forward_Draw_via0x210; the class from engine/CPlayerGui.h (_MEMBERS: PDrawBettingHUD +0x210).
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPLAYERGUI_HP13_DECLS
#define FABLE_RETAIL_CDRAWBETTINGHUD_PASS30
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawBettingHUD.h"

void CPlayerGui::DrawBettingHUD(const CEnginePrimitivePrepareInfo& info)
{
    PDrawBettingHUD->Draw(info);
}
