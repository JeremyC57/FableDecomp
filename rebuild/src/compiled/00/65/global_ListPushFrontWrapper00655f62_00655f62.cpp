// std::list<NPlayerGui::CAutoPickupBar::CAutoPickup>::push_back -- inserts before the end
// Leaf: ?push_back@?$list@VCAutoPickup@CAutoPickupBar@NPlayerGui@@V?$allocator@VCAutoPickup@CAutoPickupBar@NPlayerGui@@@std@@@std@@QAEXABVCAutoPickup@CAutoPickupBar@NPlayerGui@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00655F62.
#pragma optimize("s", on)
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CAutoPickupBar.h"
template void std::list<NPlayerGui::CAutoPickupBar::CAutoPickup >::push_back(const NPlayerGui::CAutoPickupBar::CAutoPickup&);
