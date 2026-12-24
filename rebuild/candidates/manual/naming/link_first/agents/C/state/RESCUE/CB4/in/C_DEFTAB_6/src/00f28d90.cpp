// CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsWaveDef>::Resize(long n) -- resize the wrapped vector, new elements default-constructed
// Leaf: ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCHeroSoulsWaveDef@@@@EAEXJ@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00f28d90, 99 bytes, thiscall, `ret 4` (virtual, wrapper vtable slot 1).
// Identity (proven): slot 1 of the transferable-vector wrapper vtable 0x012FB5AC (the landed Transfer<...> rows hand that {vtable, vector*} wrapper to the sub-component text loader 0x009BC120); Ego_r.pdb names the slot ?Resize@?$CPersistContext_TransferableVectorOfSubComponents@VCHeroSoulsWaveDef@@@@EAEXJ@Z; the default element it builds stores the def vtable 0x012FB498 (CHeroSoulsWaveDef).
// Callees: CDefClassBase::CDefClassBase() 0x0042D9E0, _STLP_alloc_proxy<CHeroSoulsWaveDef...>(const allocator&, pointer) 0x00F28E00 (the member vector's
//   end-of-storage proxy), vector<CHeroSoulsWaveDef>::resize(size_type, const CHeroSoulsWaveDef&) 0x00F28870, vector<CHeroSoulsCreatureDef>::~vector 0x00F26F70,
//   CResource::~CResource 0x009FC550 (after the inline CDefPointeeBase vtable store 0x01230BA0).
// Shape (family L149): T's implicit default constructor and the member vector's constructor chain are inline down to the
//   allocator proxy, whose (declared, out-of-line) constructor retail calls; the vector pointer is read before the
//   temporary is built (a named local); the temporary's implicit destructor is inline as in family L148 (no user
//   destructor: a declared one stores the derived vtable first).
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSCREATUREDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CHEROSOULSWAVEDEF_DEF_VIRTUALS
#include "engine/CHeroSoulsCreatureDef.h"
#include "engine/CHeroSoulsWaveDef.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"

namespace std {
template <> _STLP_alloc_proxy<CHeroSoulsCreatureDef*, CHeroSoulsCreatureDef, allocator<CHeroSoulsCreatureDef> >::_STLP_alloc_proxy(const allocator<CHeroSoulsCreatureDef>&, CHeroSoulsCreatureDef*);
}

inline CHeroSoulsWaveDef::CHeroSoulsWaveDef() { }

template void CPersistContext_TransferableVectorOfSubComponents<CHeroSoulsWaveDef>::Resize(long);
