// CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::Resize(long n) -- resize the wrapped vector, new elements default-constructed
// Leaf: ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCArenaRoundDef@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f35170, 99 bytes, thiscall, `ret 4` (virtual, wrapper vtable slot 1).
// Identity (proven): slot 1 of the transferable-vector wrapper vtable 0x01301C68 (the landed Transfer<...> rows hand that {vtable, vector*} wrapper to the sub-component text loader 0x009BC120); Ego_r.pdb names the slot ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCArenaRoundDef@@@@EAEXJ@Z; the default element it builds stores the def vtable 0x012FB288 (CArenaRoundDef).
// Callees: CDefClassBase::CDefClassBase() 0x0042D9E0, _STLP_alloc_proxy<CArenaRoundDef...>(const allocator&, pointer) 0x00F351E0 (the member vector's
//   end-of-storage proxy), vector<CArenaRoundDef>::resize(size_type, const CArenaRoundDef&) 0x00F34C50, vector<CArenaWaveDef>::~vector 0x00F25B70,
//   CResource::~CResource 0x009FC550 (after the inline CDefPointeeBase vtable store 0x01230BA0).
// Shape (family L149): T's implicit default constructor and the member vector's constructor chain are inline down to the
//   allocator proxy, whose (declared, out-of-line) constructor retail calls; the vector pointer is read before the
//   temporary is built (a named local); the temporary's implicit destructor is inline as in family L148 (no user
//   destructor: a declared one stores the derived vtable first).
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERABLEVECTOROFSUBCOMPONENTSGENERICTYPE_NOVTABLE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CARENAROUNDDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CARENAWAVEDEF_IMPLICIT_DTOR
#include "fable_compiler.h"
#include "engine/CArenaWaveDef.h"
#include "engine/CArenaRoundDef.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"

namespace std {
template <> _STLP_alloc_proxy<CArenaWaveDef*, CArenaWaveDef, allocator<CArenaWaveDef> >::_STLP_alloc_proxy(const allocator<CArenaWaveDef>&, CArenaWaveDef*);
}

// Inline-budget: the constructor of the class record (both PDBs), forced; Fable.exe expands it down to the constructor of the allocator proxy.
FABLE_FORCEINLINE CArenaRoundDef::CArenaRoundDef() { }

template <> inline void CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>::Resize(long size)
{
    std::vector<CArenaRoundDef>* vector = TransVector;
    vector->resize(size, CArenaRoundDef());
}

namespace {
// Fidelity: scaffolding, not retail. Never called: makes this object write the wrapper's class table and with it the function above as the pick-any copy.
void* ReferenceConstructor(std::vector<CArenaRoundDef>& value) { return new CPersistContext_TransferableVectorOfSubComponents<CArenaRoundDef>(value); }
}
