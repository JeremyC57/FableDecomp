// CEngineManager::CEngineManager() -- the engine manager singleton: an empty engine list (STLport sentinel node) and an empty changed-area vector
// Leaf: ??0CEngineManager@@QAE@XZ
// Retail: Fable.exe @ 0x00436D30, 47 bytes (16-aligned /O2 entry), thiscall `ret`, returns this.
// Identity: the stored vtable 0x01231584 is RTTI .?AVCEngineManager@@ (base CTBaseSingleton<CEngineManager>); PDB name set
// `??0CEngineManager@@QAE@XZ`. The vtable is stored only here and in the destructor (0x00436FCF) and at 0x005078C1 (the
// engine set-up that builds it in place). The catalog label CConsoleCommandBase::CConsoleCommandBase is propagated.
// Callee: malloc 0x00BFEA0E (the STLport list node allocator, 12-byte _List_node<CIEngine*>).
// Layout: Ego_r.pdb CEngineManager: Engines list<CIEngine*> +0x04 (retail STLport list = one node pointer),
// ChangedAreas vector<C2DBoxI> Ego_r +0x10 -> retail +0x08 (12 bytes).
// Shape: STLport 4.6 _List_base(a): _M_node(a, 0), then the sentinel allocated, self-linked, stored; vector() zeroes.
// CTBaseSingleton's inline constructor vptr store is dead and dropped by VC7.1.
// Model: engine/CEngineManager.h (its destructor is declared only: the deleting destructor 0x00437020 calls ~CEngineManager 0x00437040); the
// inline constructor of that header is this row's text.
#define FABLE_RETAIL_CTBASESINGLETON_INLINE_DTOR_PASS32
#include <new>
#include "engine/CEngineManager.h"

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void* ReferenceConstructor() { return new CEngineManager(); }
#pragma inline_depth()
}
