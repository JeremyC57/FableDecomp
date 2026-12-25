// CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::Resize(long n) -- resize the wrapped vector, new elements default-constructed
// Leaf: ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCHeroSoulsRoundDef@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f35970, 99 bytes, thiscall, `ret 4` (virtual, wrapper vtable slot 1).
// Identity (proven): slot 1 of the transferable-vector wrapper vtable 0x01301C7C (the landed Transfer<...> rows hand that {vtable, vector*} wrapper to the sub-component text loader 0x009BC120); Ego_r.pdb names the slot ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCHeroSoulsRoundDef@@@@EAEXJ@Z; the default element it builds stores the def vtable 0x012FB430 (CHeroSoulsRoundDef).
// Callees: CDefClassBase::CDefClassBase() 0x0042D9E0, _STLP_alloc_proxy<CHeroSoulsRoundDef...>(const allocator&, pointer) 0x00F359E0 (the member vector's
//   end-of-storage proxy), vector<CHeroSoulsRoundDef>::resize(size_type, const CHeroSoulsRoundDef&) 0x00F35450, vector<CHeroSoulsWaveDef>::~vector 0x00F26E20,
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
#define FABLE_RETAIL_CHEROSOULSROUNDDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#include "fable_compiler.h"
#include "engine/CHeroSoulsWaveDef.h"
#include "engine/CHeroSoulsRoundDef.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"

namespace std {
template <> _STLP_alloc_proxy<CHeroSoulsWaveDef*, CHeroSoulsWaveDef, allocator<CHeroSoulsWaveDef> >::_STLP_alloc_proxy(const allocator<CHeroSoulsWaveDef>&, CHeroSoulsWaveDef*);
}

// Inline-budget: the constructor of the class record (both PDBs), forced; Fable.exe expands it down to the constructor of the allocator proxy.
FABLE_FORCEINLINE CHeroSoulsRoundDef::CHeroSoulsRoundDef() { }

template <> inline void CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>::Resize(long size)
{
    std::vector<CHeroSoulsRoundDef>* vector = TransVector;
    vector->resize(size, CHeroSoulsRoundDef());
}

namespace {
// Fidelity: scaffolding, not retail. Never called: makes this object write the wrapper's class table and with it the function above as the pick-any copy.
void* ReferenceConstructor(std::vector<CHeroSoulsRoundDef>& value) { return new CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsRoundDef>(value); }
}
