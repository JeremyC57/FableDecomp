// Leaf: ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ
// Flags: /O2 /Oy /W3
// Same PDB member as the original owner. Emit the shared definition here.
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"
namespace {
typedef CBaseObject* (CBaseIntelligentPointer::*Member)() const;
template<Member Method> struct Access {
    static Member Get() { return Method; }
};
template struct Access<&CBaseIntelligentPointer::GetPItem>;
}
