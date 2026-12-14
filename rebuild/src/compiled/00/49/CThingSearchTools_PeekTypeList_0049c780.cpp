//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   __fastcall: this in ecx, type param on stack (ret 0x4); sizeof(list)=20
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/004a1cb0/respell/0049c780 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
