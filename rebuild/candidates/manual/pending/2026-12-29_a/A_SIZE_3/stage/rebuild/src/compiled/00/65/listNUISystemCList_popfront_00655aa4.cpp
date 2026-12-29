// std::list<NPlayerGui::CAutoPickupBar::CAutoPickup>::pop_front() -- erase the first element
// Leaf: ?pop_front@?$list@VCAutoPickup@CAutoPickupBar@NPlayerGui@@V?$allocator@VCAutoPickup@CAutoPickupBar@NPlayerGui@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00655AA4.
// Identity: the erase callee is landed for list<CAutoPickup>.
// Size mode: 0x00655AA4 is no multiple of 16, so the file was compiled for size (VC7.1 puts a function compiled for speed on a multiple of 16).
#pragma optimize("s", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CRGBColour.h"
#include "engine/CPlayerGui.h"
#include "engine/NPlayerGui_CAutoPickupBar.h"
template <> std::list<NPlayerGui::CAutoPickupBar::CAutoPickup>::iterator std::list<NPlayerGui::CAutoPickupBar::CAutoPickup>::erase(std::list<NPlayerGui::CAutoPickupBar::CAutoPickup>::iterator);   // out of line at 0x006553FD
template void std::list<NPlayerGui::CAutoPickupBar::CAutoPickup>::pop_front();
