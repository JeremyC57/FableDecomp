// CTCEmoteIcon::ClearPrimitives() -- clears the handle of the icon's primitive (+0x28)
// Leaf: ?ClearPrimitives@CTCEmoteIcon@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00669390, 58 bytes. Caller: CThingCreatureBase::DrawPreparePrimitivesForRendering 0x00663C40.
// Shape: CEnginePrimitiveHandle::Clear (0x0041BE70) expanded: a primitive that no one else holds is told (virtual slot 3, with the handle),
//   then the counted pointer lets it go.
#define FABLE_RETAIL_CTCEMOTEICON_LIFETIME
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CTCEmoteIcon.h"
void CTCEmoteIcon::ClearPrimitives()
{
    PrimitiveHandle.Clear();
}
