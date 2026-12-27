// NParticleEngine::CParticle::CParticle() -- default constructor: base CBaseClassNonCopyable(), own vtable, the RandomAcceleration scoped_ptr and the two CArray members zeroed by their inline constructors, then RandomAcceleration.reset() deletes any held object
// Leaf: ??0CParticle@NParticleEngine@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AF7A90, length 84 bytes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable() @ 0x0099A2F0; the held CRandomAcceleration's virtual deleting destructor
//          (vtable slot 0) on the reset path.
// Vtable 0x0129F4F0 = NParticleEngine::CParticle (rtti-vtables.tsv).
// Layout (PDB CParticle, 0xa4; retail 0x9c because the two CArray members are 12 bytes, not 16):
// Orientation +0x04 .. ClosestAttractorDistance +0x7c (plain data, not touched here),
// RandomAcceleration scoped_ptr +0x80, PrimIDList CArray<CArray<long> > +0x84,
// ParentHandleList CArray<CEnginePrimitiveHandle> +0x90.
// Shape: every zero store follows the vtable store, so the members are objects with inline
// constructors (scoped_ptr() : p(0), CArray() : data/size/capacity 0) sharing the eax zero register;
// the body's reset() re-reads the pointer it has just zeroed (`old = p; p = 0; if (old) delete old;`)
// and deletes through the virtual destructor (`push 1 ; call [eax]`).
// Class (account C, 2026-12-27): engine/CParticle.h; the object writes the class table 0x0129F4F0 (2 slots) and the deleting destructor 0x00AF7B40,
//   which gives the memory back through the class's own operator delete 0x00AF8650.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CQUATERNION_MULASSIGN
#define FABLE_RETAIL_CPARTICLE_CTOR
#include "stlport/fable_containers.h"
#include "engine/CParticle.h"

namespace NParticleEngine {

CParticle::CParticle()
{
    RandomAcceleration.reset();
}

} // namespace NParticleEngine
