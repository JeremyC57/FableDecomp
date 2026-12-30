// std::__uninitialized_copy(std::vector<std::pair<long,long>,std::allocator<std::pair<long,long> > >* first, std::vector<std::pair<long,long>,std::allocator<std::pair<long,long> > >* last, std::vector<std::pair<long,long>,std::allocator<std::pair<long,long> > >* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h: copy-construct [first, last) into raw storage at result (placement new per element), return the end
// Leaf: ??$__uninitialized_copy@PAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAV12@@std@@YIPAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@0@PAV10@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BB1CF, 43 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 8`.
// Identity: builtin; caller 005bc0fb source (stdvector_Minsertoverflow_005bc0fb.cpp) names std::vector<std::pair<long,long>,std::allocator<std::pair<long,long>>>; binder ??$__uninitialized_copy@PAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@std@@PAV12@@std@@YIPAV?$vector@U?$pair@JJ@std@@V?$allocator@U?$pair@JJ@std@@@2@@0@PAV10@00ABU__false_type@0@@Z
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over std::vector<std::pair<long,long>,std::allocator<std::pair<long,long>>>.
#pragma optimize("s",on)
// Declared only: the vector copy constructor 0x005BAEC4 calls _Vector_base(n, a) 0x005128B0, which is speed code (this unit is size code).
#define FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY
#include "stlport/fable_containers.h"
template std::vector<std::pair<long,long>,std::allocator<std::pair<long,long> > >* std::__uninitialized_copy<std::vector<std::pair<long,long>,std::allocator<std::pair<long,long> > >*,std::vector<std::pair<long,long>,std::allocator<std::pair<long,long> > >* >(std::vector<std::pair<long,long>,std::allocator<std::pair<long,long> > >*, std::vector<std::pair<long,long>,std::allocator<std::pair<long,long> > >*, std::vector<std::pair<long,long>,std::allocator<std::pair<long,long> > >*, std::__false_type const&);
