// std::__copy_ptrs(pair<EClothingSuitPart, NUISystem::CComponent*>* first, last, result, __false_type) -- passes the range to std::__copy 0x005BA371
// Leaf: ??$__copy_ptrs@PAU?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@std@@PAU12@@std@@YIPAU?$pair@W4EClothingSuitPart@@PAVCComponent@NUISystem@@@0@PAU10@00ABU__false_type@0@@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BA81B, 21 bytes.
// Body: the shared template of stlport/fable_containers.h, instantiated on the proven types. The callee is only declared.
#pragma optimize("s", on)
#pragma optimize("y", off)
#include "engine/EClothingSuitPart.h"
namespace NUISystem { class CComponent; }
#include "rebuild_abi.h"
#define FABLE_RETAIL_STLP_COPY_PTRS_FALSE_NOINLINE
#include "stlport/fable_containers.h"

namespace std {
template <> std::pair<EClothingSuitPart, NUISystem::CComponent*>* FABLE_FASTCALL __copy<std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, int>(std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, const random_access_iterator_tag&, int*);
template std::pair<EClothingSuitPart, NUISystem::CComponent*>* FABLE_FASTCALL __copy_ptrs<std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*>(std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, std::pair<EClothingSuitPart, NUISystem::CComponent*>*, const __false_type&);
}
