// CTCShop::AddShopper(CThingCreatureBase*) -- (re)registers a shopper: removes any earlier entry, then appends an intelligent pointer to the shopper to Shoppers (+0x18)
// Leaf: ?AddShopper@CTCShop@@QAEXPAVCThingCreatureBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00773DC0, length 74 bytes (+6 int3 padding).
// Callees: CTCShop::RemoveShopper(CThingCreatureBase*) @ 0x00772120, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, SetPItem @ 0x00A01B90, ~CBaseIntelligentPointer @ 0x00A01C10, the shopper container's push_back
// (const CIntelligentPointer<CThingCreatureBase>&) @ 0x0074DA40; the temporary's vtable is the CIntelligentPointer<CThingCreatureBase> copy 0x0123E7D8.
// Shape: the shopper argument is cached in edi for both uses; the temporary is a named stack CIntelligentPointer<CThingCreatureBase>.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CTCSHOP_ADDSHOPPER
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
class CPersistContext;
#include "engine/CTCShop.h"

void CTCShop::AddShopper(CThingCreatureBase* shopper)
{
    RemoveShopper(shopper);
    CIntelligentPointer<CThingCreatureBase> pointer(shopper);
    Shoppers.push_back(pointer);
}
