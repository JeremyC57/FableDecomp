// 006e2000 std::vector<std::pair<unsigned long, C3DVector> >::operator=(const vector&)
// Leaf: ??4?$vector@U?$pair@KVC3DVector@@@std@@V?$allocator@U?$pair@KVC3DVector@@@std@@@2@@std@@QAEAAV01@ABV01@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"

template std::vector<std::pair<unsigned long, C3DVector> >& std::vector<std::pair<unsigned long, C3DVector> >::operator=(const std::vector<std::pair<unsigned long, C3DVector> >&);
