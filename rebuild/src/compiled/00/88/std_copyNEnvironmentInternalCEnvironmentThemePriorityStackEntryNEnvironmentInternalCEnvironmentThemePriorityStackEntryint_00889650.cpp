// std::__copy(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry* first, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry* last, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry* result, std::random_access_iterator_tag const&, int*) -- STLport 4.6 _algobase.h: random-access counted forward copy `for (n = last - first; n > 0; --n) *result++ = *first++`, return the advanced result
// Leaf: ??$__copy@PAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAV12@H@std@@YIPAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00889650, 111 bytes, /Gr `__fastcall` TU (first argument ecx, second edx, the rest on the stack), `ret 0xc`.
// Identity: caller 00889ab0 std::vector<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry, std::allocator<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry>>::erase; callee 00888ee0 std::vector::operator=; binder ??$__copy@PAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAV12@H@std@@YIPAVCEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@PAV12@00ABUrandom_access_iterator_tag@0@PAH@Z
// Body: the STLport 4.6 template from the shared model rebuild/include/stlport/fable_containers.h, explicitly instantiated over NEnvironmentInternal::CEnvironmentThemePriorityStackEntry.
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"
template NEnvironmentInternal::CEnvironmentThemePriorityStackEntry* std::__copy<NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*,NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*,int >(NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, NEnvironmentInternal::CEnvironmentThemePriorityStackEntry*, std::random_access_iterator_tag const&, int*);
