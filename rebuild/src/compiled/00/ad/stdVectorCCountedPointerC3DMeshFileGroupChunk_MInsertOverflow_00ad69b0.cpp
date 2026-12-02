// Leaf: ?_M_insert_overflow@?$vector@V?$CCountedPointer@VC3DMeshFileGroupChunk@@@@V?$allocator@V?$CCountedPointer@VC3DMeshFileGroupChunk@@@@@std@@@std@@IAEXPAV?$CCountedPointer@VC3DMeshFileGroupChunk@@@@ABV3@ABU__false_type@2@I_N@Z
// Flags: /Gr
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_TO2D
#define FABLE_RETAIL_QUADRIC_COPY_TO_PASS30
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_DESTROY_AUX_NOINLINE_FASTCALL
#define FABLE_RETAIL_STLP_DESTROY_DISPATCH_FORCEINLINE_FASTCALL
#define FABLE_RETAIL_STLP_MALLOC_ALLOC_ALLOCATE
#define FABLE_RETAIL_STLP_MALLOC_ALLOC_DEALLOCATE
#define FABLE_RETAIL_CCHUNKEDFILECHUNK
#define FABLE_RETAIL_CCHUNKEDFILESUPERCHUNK
#define FABLE_RETAIL_C3DMESHFILEVERTICESCHUNK_CTOR
#define FABLE_RETAIL_C3DMESHFILEGROUPCHUNK
#include "engine/C2DVector.h"
#include "engine/C3DMeshFileGroupChunk.h"

typedef CCountedPointer<C3DMeshFileGroupChunk> GroupPtr;
template void std::vector<GroupPtr>::_M_insert_overflow(GroupPtr*, const GroupPtr&, const std::__false_type&, unsigned int, bool);
