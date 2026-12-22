// CEnginePrimitiveRenderer::AddPrimitive(const CEnginePrimitive&) -- adds a one-off primitive: registers it as a persistent primitive under a temporary handle (flags 4, transient) and drops the handle
// Leaf: ?AddPrimitive@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitive@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B32E90, length 134 bytes (+ int3 padding).
// Signature from Ego_r.pdb: ?AddPrimitive@CEnginePrimitiveRenderer@@QAEXABVCEnginePrimitive@@@Z (`ret 4`).
// Callees: 0x0099A2D0 CBaseClass::CBaseClass(), 0x00B324A0 CEnginePrimitiveRenderer::SetPersistentPrimitive(
// CEnginePrimitiveHandle&, const CEnginePrimitive&, unsigned long, bool), 0x0099A2E0 CBaseClass::~CBaseClass();
// the primitive's virtual slot 3 (+0x0c, last handle released, with the handle) and slot 1 (+0x04, destroy).
// Layout: CEnginePrimitiveHandle = CBaseClass vptr (own vtable 0x0122F598) + CIVCountedPointer Data (+4), an
// 8-byte frame local; the persistent primitive's reference count sits at +4.
// Shape: the handle's inline constructor (out-of-line base call, vtable store and null Data scheduled after the
// argument pushes) and its inline destructor: vtable store, `IsUnique()` -> slot 3 with the handle, then the counted
// pointer's destructor -- one null test (jump-threaded with the IsUnique test), the release through two inline
// ref-count accessors (`DecRef(); if (GetRefCount() == 0) Destroy();`: `mov esi,[ecx+4] ; lea eax,[ecx+4] ; dec esi ;
// mov edx,esi ; test edx,edx ; mov [eax],esi`), one unconditional zero store, then the out-of-line base destructor.
// The shared handle in place of a local model with an extra virtual: that model left a two-slot copy of the vftable 0x0122F598 (retail has one slot) here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#include "engine/CEnginePrimitiveHandle.h"
class CEnginePrimitive;
// NF150: the member declarations come from engine/CEnginePrimitiveRenderer.h (was a local CEnginePrimitiveRenderer_Methods stand-in):
// AddPrimitive and its callee SetPersistentPrimitive 0x00B324A0, Ego_r.pdb / FableWin.pdb spellings.
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDPRIMITIVE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_SETPERSISTENTPRIMITIVE
#include "engine/CEnginePrimitiveRenderer.h"

void CEnginePrimitiveRenderer::AddPrimitive(const CEnginePrimitive& primitive)
{
    CEnginePrimitiveHandle handle;
    SetPersistentPrimitive(handle, primitive, 4, true);
}