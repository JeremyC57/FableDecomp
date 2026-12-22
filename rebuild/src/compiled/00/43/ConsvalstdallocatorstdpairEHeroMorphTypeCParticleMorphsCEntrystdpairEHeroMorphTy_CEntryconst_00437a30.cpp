// CPlayerGui::FlashQuickAccessDPadIcon(EXboxControllerButton button, bool flash) -- forward to the quick-access icons drawer (PDrawQuickAccessIcons +0x1d8)
// Leaf: ?FlashQuickAccessDPadIcon@CPlayerGui@@QAEXW4EXboxControllerButton@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00437A30, 11 bytes (`mov ecx,[ecx+1d8h] ; jmp 0x00643FE4`). Form of the landed sibling 0x00437A10.
// Names: Ego_r.pdb / FableWin.pdb, this function and its callee ?ToggleFlash@CDrawQuickAccessIcons@NPlayerGui@@QAEXW4EXboxControllerButton@@_N@Z.
// B_SH_VECOVF_POD (2026-12-22): the row leaves the shared stand-in T::Run for its PDB name on engine/CPlayerGui.h. Bytes unchanged.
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
#define FABLE_RETAIL_CPLAYERGUI_FLASHDPADICON
#define FABLE_RETAIL_NPLAYERGUI_CDRAWQUICKACCESSICONS_TOGGLEFLASH
#include "fable_string.h"
#include "stlport/fable_containers.h"
enum EXboxControllerButton;   // the two headers name it (engine/CGamePlayerInterface.h declares it only under FABLE_RETAIL_EXPRESSION_FRAME)
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CDrawQuickAccessIcons.h"

void CPlayerGui::FlashQuickAccessDPadIcon(EXboxControllerButton button, bool flash)
{
    PDrawQuickAccessIcons->ToggleFlash(button, flash);
}
