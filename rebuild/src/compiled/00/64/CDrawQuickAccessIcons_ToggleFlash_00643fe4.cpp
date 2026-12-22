// NPlayerGui::CDrawQuickAccessIcons::ToggleFlash(EXboxControllerButton button, bool flash) -- remember the button whose icon flashes, or none
// Leaf: ?ToggleFlash@CDrawQuickAccessIcons@NPlayerGui@@QAEXW4EXboxControllerButton@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00643FE4, 18 bytes (`mov al,[esp+8] ; neg al ; sbb eax,eax ; and eax,[esp+4] ; mov [ecx+3Ch],eax`). Size TU.
// Names: Ego_r.pdb / FableWin.pdb; FlashButton +0x3c is the header's member.
// B_SH_VECOVF_POD (2026-12-22): the row takes its PDB name on engine/NPlayerGui_CDrawQuickAccessIcons.h. Bytes unchanged.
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
#define FABLE_RETAIL_NPLAYERGUI_CDRAWQUICKACCESSICONS_TOGGLEFLASH
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
enum EXboxControllerButton;
#include "engine/NPlayerGui_CDrawQuickAccessIcons.h"
#pragma optimize("s", on)

namespace NPlayerGui {
void CDrawQuickAccessIcons::ToggleFlash(EXboxControllerButton button, bool flash)
{
    FlashButton = flash ? button : (EXboxControllerButton)0;
}
}
