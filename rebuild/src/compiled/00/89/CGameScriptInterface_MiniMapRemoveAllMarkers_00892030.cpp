// Leaf: ?MiniMapRemoveAllMarkers@CGameScriptInterface@@UBEXXZ
// Switch route (NF318, 2026-11-23): defined on the real class of engine/CGameScriptInterface.h under its class-model switch FABLE_RETAIL_NSCRIPT (was the flattened
//   free stand-in ?CGameScriptInterface_MiniMapRemoveAllMarkers@@YIXPAX@Z); the retail RTTI vftable placement (ghidra_out/labels_rtti_port.tsv) names this PDB member here.
// NF558 (2026-11-30, callee NAME_FIX R499-2): retail `mov ecx,[0x013B8790] ; call 0x00437CE0 ; mov ecx,eax ; jmp 0x0082A300`:
//   the CPlayerGui singleton (CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass), CPlayerGui::GetMiniMap 0x00437CE0 (the spelling the
//   landed 0x00603000 binds there) and CMiniMapDisplay::RemoveAllMarkers 0x0082A300 (its landed self), as Ego_r 0x008CEFC0 (call
//   ?GetMiniMap@CPlayerGui@@QAEAAVCMiniMapDisplay@@XZ, jmp ?RemoveAllMarkers@CMiniMapDisplay@@QAEXXZ) and FableWin 0x02A88DC0 do.
//   Was the stand-ins g_obj / @get_sub@4 / @sub_method@4.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GETMINIMAP
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CMINIMAPDISPLAY
#include "engine/CGameScriptInterface.h"   // switch route: the real class model
#include "engine/CPlayerGui.h"
#include "engine/CMiniMapDisplay.h"

void CGameScriptInterface::MiniMapRemoveAllMarkers() const
{
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().GetMiniMap().RemoveAllMarkers();
}
