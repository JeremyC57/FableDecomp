// CEnginePrimitiveHandle::SetData(CEnginePersistentPrimitiveBase*) -- clear the handle (telling a uniquely held primitive that its last handle is going) and adopt the given primitive pointer
// Leaf: ?SetData@CEnginePrimitiveHandle@@QAEXPAVCEnginePersistentPrimitiveBase@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B38780, 99 bytes (+ int3 padding; `ret 4`).
// Label correction: the catalog calls this CObject::~CObject (propagated); a destructor takes no argument. The body is Clear() followed by the
//   adoption of the raw pointer (no AddRef: the caller hands over its reference).
// Callees: the primitive's virtual slots 3 NotifyReleased (+0xc) and 1 Delete (+4).
// Shape: engine/CEnginePrimitiveHandle.h's inline SetData, `Clear(); Data.Reset(data);`: Clear() tells a uniquely held primitive and releases it (zero
//   store inside the null test, then the second store), Reset releases again and stores the pointer.
// Selection: retail expands this member in its callers (0x00B3A180, 0x00BBCF70), so it is an inline member with one kept copy. It is emitted pick-any here;
//   as an out-of-line definition it was strong and met the copies of those two rows in the link (LNK2005).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#include "engine/CEnginePrimitiveHandle.h"

namespace {   // Fidelity: scaffolding, not retail (emits the inline member's pick-any COMDAT, as its callers' copies; never called; the form of 0x008C3510)
typedef void (CEnginePrimitiveHandle::*SetDataPtr)(CEnginePersistentPrimitiveBase*);
SetDataPtr AddressOfSetData() { return &CEnginePrimitiveHandle::SetData; }
}
