// CTCShop::AddShopper(CThingCreatureBase*) -- (re)registers a shopper: removes any earlier entry, then appends an intelligent pointer to the shopper to the shopper list at +0x18
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00773DC0, length 74 bytes (+6 int3 padding).
// Callees: CTCShop::RemoveShopper(CThingCreatureBase*) @ 0x00772120, CBaseIntelligentPointer::CBaseIntelligentPointer
// @ 0x00A01B10, SetPItem @ 0x00A01B90, ~CBaseIntelligentPointer @ 0x00A01C10, the shopper container's push_back
// (const CIntelligentPointer<CThingCreatureBase>&) @ 0x0074DA40; the temporary's vtable is the CIntelligentPointer<CThingCreatureBase> copy 0x0123E7D8.
// Shape: the shopper argument is cached in edi for both uses; the temporary is a named stack CIntelligentPointer<CThingCreatureBase>.
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
class CBaseObject;
class CThing;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
class CThingCreatureBase;


class CThingCreatureBase;

#include "stlport/fable_containers.h"
namespace std {
template <> void vector<CIntelligentPointer<CThingCreatureBase> >::push_back(const CIntelligentPointer<CThingCreatureBase>& shopper);   // 0x0074DA40, called here, not expanded
}

class CTCShop { public:
    unsigned char _pad[0x18];
    std::vector<CIntelligentPointer<CThingCreatureBase> > m_shoppers;   // +0x18
    void RemoveShopper(CThingCreatureBase* shopper);     // 0x00772120
    void AddShopper(CThingCreatureBase* shopper);
};

void CTCShop::AddShopper(CThingCreatureBase* shopper)
{
    RemoveShopper(shopper);
    CIntelligentPointer<CThingCreatureBase> pointer;
    pointer.SetPItem((CBaseObject*)shopper);
    m_shoppers.push_back(pointer);
}