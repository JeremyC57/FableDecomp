// CPlayerGui::ForceMiniMapToBeNotCentered() -- forwards to the mini-map drawer (PDrawMiniMap +0x160)
// Leaf: ?ForceMiniMapToBeNotCentered@CPlayerGui@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004378E0: `mov ecx,[ecx+160h] ; jmp 0x00643EA2` (NPlayerGui::CDrawMiniMap::ForceToBeNotCentered).
// Name evidence: Ego_r.pdb 0x0044A580 + FableWin.pdb 0x01A7FF00 ?ForceMiniMapToBeNotCentered@CPlayerGui@@QAEXXZ; retail symbol map tier P1 (ref).
//   Was the shared made-up stand-in `?Run@T@@QAEXXZ` (group-1 collision). Form: the landed sibling forward 0x004378C0 CPlayerGui::UpdateMiniMapMarkers.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_MEMBERS
#define FABLE_RETAIL_CPLAYERGUI_LF5_FORWARDS
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER
#define FABLE_RETAIL_NHEROINFORMATIONSCREENS_CMANAGER_LAYOUT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_CLASS
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_FORCETOBENOTCENTERED
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CPlayerGui.h"
#include "engine/CDrawMiniMap.h"

void CPlayerGui::ForceMiniMapToBeNotCentered()
{
    PDrawMiniMap->ForceToBeNotCentered();
}
