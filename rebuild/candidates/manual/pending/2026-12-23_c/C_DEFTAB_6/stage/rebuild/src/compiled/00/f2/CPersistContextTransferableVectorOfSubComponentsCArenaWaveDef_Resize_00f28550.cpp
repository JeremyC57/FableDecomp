// CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::Resize(long n) -- resize the wrapped vector, new elements default-constructed
// Leaf: ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCArenaWaveDef@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f28550, 99 bytes, thiscall, `ret 4` (virtual, wrapper vtable slot 1).
// Identity (proven): slot 1 of the transferable-vector wrapper vtable 0x012FB598 (the landed Transfer<...> rows hand that {vtable, vector*} wrapper to the sub-component text loader 0x009BC120); Ego_r.pdb names the slot ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCArenaWaveDef@@@@EAEXJ@Z; the default element it builds stores the def vtable 0x012FB2F0 (CArenaWaveDef).
// Callees: CDefClassBase::CDefClassBase() 0x0042D9E0, _STLP_alloc_proxy<CArenaWaveDef...>(const allocator&, pointer) 0x00F285C0 (the member vector's
//   end-of-storage proxy), vector<CArenaWaveDef>::resize(size_type, const CArenaWaveDef&) 0x00F28100, vector<CArenaCreatureDef>::~vector 0x00F25CE0,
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
#define FABLE_RETAIL_CARENAWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CARENACREATUREDEF_IMPLICIT_DTOR
#include "fable_compiler.h"
#include "engine/CArenaCreatureDef.h"
#include "engine/CArenaWaveDef.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"

namespace std {
template <> _STLP_alloc_proxy<CArenaCreatureDef*, CArenaCreatureDef, allocator<CArenaCreatureDef> >::_STLP_alloc_proxy(const allocator<CArenaCreatureDef>&, CArenaCreatureDef*);
}

// Inline-budget: the constructor of the class record (both PDBs), forced; Fable.exe expands it down to the constructor of the allocator proxy.
FABLE_FORCEINLINE CArenaWaveDef::CArenaWaveDef() { }

template <> inline void CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::Resize(long size)
{
    std::vector<CArenaWaveDef>* vector = TransVector;
    vector->resize(size, CArenaWaveDef());
}

namespace {
// Fidelity: scaffolding, not retail. Never called: makes this object write the wrapper's class table and with it the function above as the pick-any copy.
void* ReferenceConstructor(std::vector<CArenaWaveDef>& value) { return new CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>(value); }
}
