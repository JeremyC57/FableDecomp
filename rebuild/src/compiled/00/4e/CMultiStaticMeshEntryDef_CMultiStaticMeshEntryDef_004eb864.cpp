// Leaf: ??0CMultiStaticMeshEntryDef@@QAE@ABV0@@Z
// CMultiStaticMeshEntryDef::CMultiStaticMeshEntryDef(const CMultiStaticMeshEntryDef& other) -- copy constructor: the CDefClassBase base copied (0x0046644C), this class's vtable (0x012438A4), then the dword at +0x28, the two bytes +0x2c / +0x2d and the dwords +0x30 / +0x34 copied memberwise
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CSUBDEFCLASSBASE_COPY_FORCEINLINE
#define FABLE_RETAIL_CMULTISTATICMESHENTRYDEF
#include "fable_compiler.h"
#include "engine/CMultiStaticMeshEntryDef.h"

namespace {
// Fidelity: scaffolding, not retail. Never called; it stands before the pragma, so that VC7.1 writes the copy constructor and the deleting destructor of the
// base with the setting of their homes.
void FirstUse(CSubDefClassBase* object, const CSubDefClassBase& other) { object->CSubDefClassBase::CSubDefClassBase(other); }
}
#pragma optimize("s", on)

// Retail: Fable.exe (TLC, VC7.1) function @ 0x004EB864, length 57 bytes.
// Callees: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C. Shape: the size-optimised module (every member through eax/al), the source in edi, `this` in esi, `ret 4`.

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
void* ReferenceConstructor(class CMultiStaticMeshEntryDef const & a0) { return new CMultiStaticMeshEntryDef(a0); }
}
