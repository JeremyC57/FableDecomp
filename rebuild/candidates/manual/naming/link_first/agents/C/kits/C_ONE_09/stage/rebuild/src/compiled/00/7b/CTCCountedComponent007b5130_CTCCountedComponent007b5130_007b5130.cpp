// Leaf: ??1CTCGuard@@UAE@XZ
// CTCCountedComponent_007b5130::~CTCCountedComponent_007b5130() -- destroy the member at +0x14, release the counted pointer at +0xc, then ~CTCBase
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007B5130, length 43 bytes.
// Callees: the +0x14 member's destructor @ 0x007B4D60 (the manifest label of that address, "CBankFileAsyncData::FreeBuffer", is propagated), the counted
// object's virtual slot 1 (`call [eax+4]`, Delete) when the release at +0xc drops the count to zero, CTCBase::~CTCBase @ 0x00686830 (tail jump).
// The chunk label is propagated; no vtable of this class is stored before the members go (abstract novtable component class), named by what it owns.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_GUARD_REACT_TO_BRIBE_PASS27
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_STLP_DEQUE_DTOR_DECL_ONLY
#include "engine/ETCInterfaceType.h"
#include "engine/EOpinionDeedType.h"
#include "engine/CTCGuard.h"
namespace {
void DestroyOne(CTCGuard* object) { object->CTCGuard::~CTCGuard(); }
}
