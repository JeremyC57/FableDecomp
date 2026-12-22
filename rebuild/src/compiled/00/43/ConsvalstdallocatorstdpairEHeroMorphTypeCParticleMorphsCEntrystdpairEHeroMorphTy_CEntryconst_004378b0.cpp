// CPlayerGui::SetMiniMapRegion(const CRegion&) -- forward to the mini-map drawer's SetRegion through the counted pointer PDrawMiniMap (+0x160)
// Leaf: ?SetMiniMapRegion@CPlayerGui@@QAEXABVCRegion@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004378B0, 11 bytes: `mov ecx,[ecx+160h] ; jmp 0x0064DFDE` (the reference passes through).
// Name: Ego_r.pdb and FableWin.pdb; both callers, 0x004A3740 (twice) and 0x0057DF85, bind it. Was the shared stand-in ?Run@T@@QAEXXZ.
// Callee: NPlayerGui::CDrawMiniMap::SetRegion 0x0064DFDE (landed under its PDB name).
// Headers: as the landed sibling 0x004378C0 UpdateMiniMapMarkers, plus FABLE_RETAIL_CPLAYERGUI_MINIMAPREGIONLOAD and the new declaration opt-in
//   FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_SETREGION of engine/CDrawMiniMap.h.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_MINIMAPREGIONLOAD
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_CLASS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_SETREGION
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/CDrawMiniMap.h"

void CPlayerGui::SetMiniMapRegion(const CRegion& region)
{
    PDrawMiniMap->SetRegion(region);
}
