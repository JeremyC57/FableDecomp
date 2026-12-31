// std::vector<const NHeroInformationScreens::CBase*>::push_back(const NHeroInformationScreens::CBase* const&) -- append one pointer, reallocating when full
// Leaf: ?push_back@?$vector@PBVCBase@NHeroInformationScreens@@V?$allocator@PBVCBase@NHeroInformationScreens@@@std@@@std@@QAEXABQBVCBase@NHeroInformationScreens@@@Z
// Retail: Fable.exe @ 0x0066EDA6, 49 bytes, `ret 4`; callers NHeroInformationScreens::CManager::GetAllRegisteredScreens
// (0x0066E974) and GetAllRegisteredInventoryScreens (0x0066EA32), whose Ego_r.pdb signatures take
// vector<const NHeroInformationScreens::CBase*>&. Catalog label std::vector::InsertValue is descriptive only: this is
// STLport push_back -- finish != end_of_storage: construct *finish = x (null-checked placement new), ++finish; else
// _M_insert_overflow(finish, x, __true_type(), 1, true) (0x0066ED1D).
// Layout: STLport vector {_M_start +0, _M_finish +4, _M_end_of_storage +8}.
// Opt: size TU with frame pointers (`push ebp / mov ebp,esp`, unaligned entry; the named __true_type tag local lives in a dead
// argument byte, `lea edx,[ebp+0Bh]`; a `__true_type()` temporary is zeroed with stosb instead).
#pragma optimize("s", on)
#pragma optimize("y", off)
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
namespace NHeroInformationScreens { class CBase; }
template void std::vector<const NHeroInformationScreens::CBase*>::push_back(const NHeroInformationScreens::CBase* const&);
