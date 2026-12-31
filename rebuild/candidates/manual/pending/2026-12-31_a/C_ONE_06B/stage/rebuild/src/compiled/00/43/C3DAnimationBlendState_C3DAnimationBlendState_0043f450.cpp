// CEnginePrimitiveHandle::CEnginePrimitiveHandle(const CEnginePrimitiveHandle& other) -- share the other handle's primitive and count the new reference
// Leaf: ??0CEnginePrimitiveHandle@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0043F450, thiscall, `ret 4`.
// Name: all three PDB name sets. The class table it stores is ??_7CEnginePrimitiveHandle@@6B@ 0x0122F598.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/CEnginePrimitiveHandle.h"

namespace {
// Fidelity: scaffolding, not retail. With this use VC7.1 expands Clear and ~CIVCountedPointer in the deleting destructor beside the class table, as in 0x0041C500.
void UseHandle() { CEnginePrimitiveHandle handle; }
// The copy constructor is compiler-generated (no body in any PDB); this use makes VC7.1 write it, as the pick-any copy that 0x005ED940 has too.
void CopyHandle(const CEnginePrimitiveHandle& other) { CEnginePrimitiveHandle handle(other); }
}
