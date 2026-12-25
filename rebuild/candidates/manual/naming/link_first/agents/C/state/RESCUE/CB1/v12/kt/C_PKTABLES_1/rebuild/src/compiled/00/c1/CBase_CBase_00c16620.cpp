// CDefaultAllocator::~CDefaultAllocator() -- compiler-generated: puts the base's class table 0x0129D264 back
// Leaf: ??1CDefaultAllocator@@UAE@XZ
// Naming (kit C_PKTABLES_1, 2026-12-25): the self was ??1T@@QAE@XZ.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C16620, 7 bytes.
// Called by the deleting destructor 0x00C16730 and by the exit function 0x0122ADF0 of the library's allocator object.
#define FABLE_RETAIL_CDEFAULTALLOCATOR_IMPLICIT_DTOR
#include "libpk/CDefaultAllocator.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the implicit destructor, so that this object emits it; never called)
void Destroy(CDefaultAllocator* object) { object->CDefaultAllocator::~CDefaultAllocator(); }
}
