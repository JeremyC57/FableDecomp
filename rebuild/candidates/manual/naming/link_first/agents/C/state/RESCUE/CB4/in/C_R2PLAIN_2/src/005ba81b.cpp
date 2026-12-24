// std::__copy_ptrs<std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*> (thunk to std::__copy<std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, int>, 0x005BA371)
// Leaf: ??$__copy_ptrs@PAU?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@std@@PAU12@@std@@YIPAU?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@0@PAU10@00ABU__false_type@0@@Z
// Body: STLport 4.6 _algobase.h __copy_ptrs with the __false_type tag, as in the landed 0x005F82FB. The callee is only declared.
#pragma optimize("s", on)
#pragma optimize("y", off)              // frame pointer kept in this TU
#include "engine/EClothingSuitPart.h"
namespace NUISystem { class CComponent; }
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "stlport/fable_containers.h"

namespace std {
template <> std::pair<EClothingSuitPart, NUISystem::CComponent*>* FABLE_FASTCALL __copy<std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, int>(std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, const random_access_iterator_tag&, int*);
template std::pair<EClothingSuitPart, NUISystem::CComponent*>* FABLE_FASTCALL __copy_ptrs<std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*>(std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, const __false_type&);
}
