// CACompressor::~CACompressor() -- the compiler-generated destructor: frees OwnWorkspace (+0x10), then ~CBaseClass
// Leaf: ??1CACompressor@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00529CC0.
// Identity: Ego_r.pdb layout (vector<unsigned char> OwnWorkspace, retail +0x10; base CBaseClass); FableWin.pdb emits the name in thing_manager.obj,
//   the object of the retail neighbours. No byte twin, no caller.
// Callees: free 0x00BFEA14, ~CBaseClass 0x0099A2E0 (tail jump).
// Form: the class type record in Ego_r.pdb and FableWin.pdb flags the destructor compiler-generated (compgen=1), and the retail body stores no
//   vftable, so it is the implicit destructor. Was the propagated label CTCInventoryItem::OnDie.
#define FABLE_RETAIL_CACOMPRESSOR
#define FABLE_RETAIL_CACOMPRESSOR_IMPLICIT_DTOR_PASS33
#include "engine/CACompressor.h"

// Emission harness (owner 2026-12-19, compiler-generated destructors land in their implicit form); not a retail function.
namespace {   // Fidelity: scaffolding, not retail: makes this file emit the implicit destructor
typedef CACompressor Emitted;
void EmitDestructor(Emitted* object) { object->Emitted::~Emitted(); }
}
