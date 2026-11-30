#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CPLAYERGUI
#define FABLE_RETAIL_CPLAYERGUI_GUIMODE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_CHANGE_TEXT_PASS23
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_PASS23
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_NPLAYERGUI_CSTATBAR_IMPLICIT_DTOR
#define FABLE_RETAIL_NPLAYERGUI_CMULTISTATBAR_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/CRGBColour.h"
#include "engine/NPlayerGui_CAutoPickupBar.h"
#include "engine/CCountedPointer.h"
namespace std { template<> _List_base<NPlayerGui::CAutoPickupBar::CAutoPickup, allocator<NPlayerGui::CAutoPickupBar::CAutoPickup> >::~_List_base(); }
template void FABLE_FASTCALL CCountedPointer<NPlayerGui::CAutoPickupBar>::DeleteData(void*);
