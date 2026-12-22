// NUISystem::CScrollBarOutside::SetScrollBar(CComponent*) -- keep the scroll bar this area belongs to
// Leaf: ?SetScrollBar@CScrollBarOutside@NUISystem@@UAEXPAVCComponent@2@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005590B0.
// Name: slot 152 of the class vftable 0x0124B54C (RTTI); both PDBs; PScrollBar +0x194.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CSCROLLBAROUTSIDE_SCROLLBAR_PASS26
#include "engine/NUISystem_CScrollBarOutside.h"

void NUISystem::CScrollBarOutside::SetScrollBar(CComponent* scroll_bar)
{
    PScrollBar = scroll_bar;
}
