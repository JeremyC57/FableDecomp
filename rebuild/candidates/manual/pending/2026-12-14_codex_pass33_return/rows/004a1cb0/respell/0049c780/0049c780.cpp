// Flags: /O2 /Oy /W3
// Leaf: ?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCLASSFACTORY
#define FABLE_RETAIL_CCLASSFACTORY_TYPEACCESSORS
#define FABLE_RETAIL_CTHINGMANAGER
#define FABLE_RETAIL_CTHINGMANAGER_FILLRENDERLISTS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#include "engine/CThingManager.h"
#include "engine/CThingSearchTools.h"

inline __declspec(noinline) const std::list<CClass*>& CThingSearchTools::PeekTypeList(long type) const
{
    return ThingManager.GetTypeList(static_cast<unsigned char>(type));
}

namespace {
// Fidelity: scaffolding, not retail. Retain the same selectable member as the
// marker specializations without widening its protected interface.
class TypeListAccess : public CThingSearchTools {
public:
    typedef const std::list<CClass*>& (CThingSearchTools::*Lookup)(long) const;
    static Lookup Address() { return &TypeListAccess::PeekTypeList; }
};
TypeListAccess::Lookup ReferenceTypeList() { return TypeListAccess::Address(); }
}
