// std::__uninitialized_copy(CLipSyncPhonemeSample* first, CLipSyncPhonemeSample* last, CLipSyncPhonemeSample* result, std::__false_type const&) -- STLport 4.6 _uninitialized.h: copy-construct [first, last) into raw storage at result (placement new per element), return the end
// Leaf: ??$__uninitialized_copy@PAVCLipSyncPhonemeSample@@PAV1@@std@@YIPAVCLipSyncPhonemeSample@@PAV1@00ABU__false_type@0@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A49BC0, 70 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 8`.
// Identity: caller 00a4ac60 source (stdvector_Minsertoverflow_00a4ac60.cpp) names CLipSyncPhonemeSample; binder ??$__uninitialized_copy@PAVCLipSyncPhonemeSample@@PAV1@@std@@YIPAVCLipSyncPhonemeSample@@PAV1@00ABU__false_type@0@@Z
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over CLipSyncPhonemeSample.
#include "stlport/fable_containers.h"
#include "engine/CLipSyncPhonemeSample.h"

template CLipSyncPhonemeSample* std::__uninitialized_copy<CLipSyncPhonemeSample*, CLipSyncPhonemeSample*>(CLipSyncPhonemeSample*, CLipSyncPhonemeSample*, CLipSyncPhonemeSample*, const std::__false_type&);
