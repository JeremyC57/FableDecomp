#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_PALETTE_BUILD_PASS30
#define FABLE_RETAIL_STLP_VECTOR_RESIZE_VALUE_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTOR_DECL
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CARENAWAVEDEF_IMPLICIT_DTOR
#define FABLE_RETAIL_CARENACREATUREDEF_IMPLICIT_DTOR
#include "engine/CArenaWaveDef.h"
#include "engine/CPersistContext_TransferableVectorOfSubComponents.h"

namespace std {
// Declared only: Fable.exe calls the constructor of the end-of-storage proxy, 0x00F285C0.
template<> _STLP_alloc_proxy<CArenaCreatureDef*, CArenaCreatureDef, allocator<CArenaCreatureDef> >::_STLP_alloc_proxy(const allocator<CArenaCreatureDef>&, CArenaCreatureDef*);
}

inline CArenaWaveDef::CArenaWaveDef() { }

template void CPersistContext_TransferableVectorOfSubComponents<CArenaWaveDef>::Resize(long);
