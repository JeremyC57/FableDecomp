// CPhysicsMeshObject::~CPhysicsMeshObject() -- release the counted physics mesh at +4 (count at +4 of the mesh, destroyed through its virtual slot 1) and null it, then the out-of-line CBaseClass destructor (tail jump)
// Leaf: ??1CPhysicsMeshObject@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A127D0, length 41 bytes.
// Vtables: CPhysicsMeshObject 0x0125D084 (rtti-vtables.tsv); the base destructor @ 0x0099A2E0 only
// stores the CBaseClass vtable 0x01231710 (its constructor 0x0099A2D0 is the base of the landed
// CPhysicsMeshObject constructor 0x006A6B80).
// Callees: the mesh's virtual release (slot 1, `call [eax+4]`), CBaseClass::~CBaseClass @ 0x0099A2E0.
// Shape: own vtable store first, then the Mesh member's own inline counted-pointer
// destructor (pointee kept in ecx for `dec [ecx+4]` and the vtable fetch, member cleared inside the
// null test), then the base destructor as a sibling tail jump. PDB layout: Mesh
// CIVCountedPointer<const CPhysicsMesh> +4, PositionMatrix +8, Scale +0x38, OO_Scale +0x3C (engine/CPhysicsMeshObject.h).
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CPHYSICSMESHOBJECT
#include "engine/CPhysicsMesh.h"
#include "engine/CPhysicsMeshObject.h"

// Inline-budget: auto_inline(off) -- the deleting destructor 0x006A6BA0 calls this destructor (0x006A6BA3 `call 0x00A127D0`).
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
CPhysicsMeshObject::~CPhysicsMeshObject()
{
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
