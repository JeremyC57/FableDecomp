// std::vector<const NHeroInformationScreens::CBase*>::erase(first, last) -- moves the tail down with __copy_trivial and sets the new end
// Leaf: ?erase@?$vector@PBVCBase@NHeroInformationScreens@@V?$allocator@PBVCBase@NHeroInformationScreens@@@std@@@std@@QAEPAPBVCBase@NHeroInformationScreens@@PAPBV34@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0066ECE6, 30 bytes, `ret 8`. Callers: the inlined clear() of 0x0066E941 and 0x0066E9E9, and the
// clear() at 0x0066ED12. Callee: __copy_trivial 0x00405BA0 (__fastcall). _Destroy of plain pointers writes no code.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_COPY_TRIVIAL_OUTOFLINE
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
namespace NHeroInformationScreens { class CBase; }
namespace std {
void* __fastcall __copy_trivial(const void* first, const void* last, void* result);   // 0x00405BA0
template<> inline vector<const NHeroInformationScreens::CBase*>::iterator
vector<const NHeroInformationScreens::CBase*>::erase(iterator first, iterator last)
{
    iterator result = static_cast<iterator>(__copy_trivial(last, this->_M_finish, first));
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}
}
namespace {
typedef std::vector<const NHeroInformationScreens::CBase*> ScreenArray;
typedef ScreenArray::iterator (ScreenArray::*EraseRange)(ScreenArray::iterator, ScreenArray::iterator);
static EraseRange SelectEraseRange() { return &ScreenArray::erase; }   // writes the pick-any function
typedef EraseRange (*Selector)();
static Selector const& selector = &SelectEraseRange;
}
