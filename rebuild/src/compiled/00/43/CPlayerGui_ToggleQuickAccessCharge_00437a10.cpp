// CPlayerGui::ToggleQuickAccessCharge() -- the quick-access icons drawer's ToggleCharge (the forward through PDrawQuickAccessIcons +0x1d8)
// Leaf: ?ToggleQuickAccessCharge@CPlayerGui@@QAEXJ_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437A10, 11 bytes (`mov ecx,[ecx+d] ; jmp`). Names: Ego_r.pdb / FableWin.pdb ?ToggleQuickAccessCharge@CPlayerGui@@QAEXJ_N@Z
//   (engine/CPlayerGui.h) and the callee 0x0064D92A ?ToggleCharge@CDrawQuickAccessIcons@NPlayerGui@@QAEXJ_N@Z (engine/NPlayerGui_CDrawQuickAccessIcons.h).
// HP15 (2026-11-29, HP14 item 3 sub-shapes, RHP12-3): was the flat stand-in T::Run; the class from engine/CPlayerGui.h (_MEMBERS: PDrawQuickAccessIcons +0x1d8).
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
#define FABLE_RETAIL_NPLAYERGUI_CDRAWQUICKACCESSICONS_HP15_DECLS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
enum EXboxControllerButton;   // the drawer's FlashButton member type (engine/CGamePlayerInterface.h declares it only under FABLE_RETAIL_EXPRESSION_FRAME)
#include "engine/NPlayerGui_CDrawQuickAccessIcons.h"

void CPlayerGui::ToggleQuickAccessCharge(long button, bool charge)
{
    PDrawQuickAccessIcons->ToggleCharge(button, charge);
}
