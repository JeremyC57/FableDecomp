// Leaf: ??$__uninitialized_fill_n@PAV?$CCountedPointer@VC3DMeshFileGroupChunk@@@@IV1@@std@@YIPAV?$CCountedPointer@VC3DMeshFileGroupChunk@@@@PAV1@IABV1@ABU__false_type@0@@Z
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
template GroupPtr* FABLE_FASTCALL std::__uninitialized_fill_n<GroupPtr*,unsigned int,GroupPtr>(GroupPtr*, unsigned int, const GroupPtr&, const std::__false_type&);
