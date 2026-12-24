// NUISystem::CText::GetSize() const -- returns the component's Size
// Leaf: ?GetSize@CText@NUISystem@@UBE?AVC2DVector@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054FF30, thiscall, `ret 4` (the result goes through the hidden pointer).
// Identity: slot 23 of the NUISystem::CText vtable 0x01249CCC, and in no other table; slot 23 is GetSize in the CComponent table. FableWin.pdb spells the function as above.
//   It copies the two words at +0xCC (CComponent::Size, engine/NUISystem_CComponent.h).
#define FABLE_RETAIL_CTEXT_OVERRIDES
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CTEXT
#define FABLE_RETAIL_CTEXT_LAYOUT
#include "engine/CText.h"
namespace NUISystem {
C2DVector CText::GetSize() const
{
    return Size;
}
}
