// NPlayerGui::CDrawMiniMap::UpdateMarkers(bool now) -- updates the markers of the mini map display (+0x28)
// Leaf: ?UpdateMarkers@CDrawMiniMap@NPlayerGui@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00643E9A, 8 bytes: `add ecx,28h ; jmp 0x0082B7C0` (CMiniMapDisplay::UpdateMarkers).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_RISE_REMOVE_UNDERGROUND_PASS33
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_PASS26
#define FABLE_RETAIL_NPLAYERGUI_CDRAWMINIMAP_TYPED_UPDATEMARKERS
#include "fable_string.h"
#include "engine/CDrawMiniMap.h"
void NPlayerGui::CDrawMiniMap::UpdateMarkers(bool now)
{
    MiniMap.UpdateMarkers(now);
}
