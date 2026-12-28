#ifndef FABLE_STLPORT_VECTOR_SAVE_LIST_SIZE_H
#define FABLE_STLPORT_VECTOR_SAVE_LIST_SIZE_H
// The vector members of the saved-game lists that Fable.exe holds as size code: vector<CDateAndTime>::resize(n, x) 0x004861F7 and resize(n) 0x0048623F,
// vector<long>::clear 0x00485D1A, vector<CCharString>::clear 0x00485FE8. For units whose other vector members are speed code (rows 0x0047FE83, 0x00597DF7):
// VC7.1 gives a member template the mode at the end of the file, an explicit specialization the mode at its definition. The text is that of
// stlport/fable_containers.h (size() written out: at this place VC7.1 calls it). Include it after the row's defines and before the row's own optimize pragma: it
// ends with optimize("", on). Fidelity: scaffolding, not retail: which unit a pick-any copy came from is a link-order fact.
#include "stlport/fable_containers.h"
#include "../fable_string.h"
#include "engine/CDateAndTime.h"
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> inline void vector<long>::clear() { erase(begin(), end()); }
template<> inline void vector<CCharString>::clear() { erase(begin(), end()); }
template<> inline void vector<CDateAndTime>::resize(size_type n, const CDateAndTime& x)
{
    if (n < size_type(this->_M_finish - this->_M_start))
        erase(begin() + n, end());
    else
        _M_fill_insert(end(), n - size_type(this->_M_finish - this->_M_start), x);
}
#ifdef _MSC_VER
#pragma optimize("y", off)     // 0x0048623F alone has a frame pointer
#endif
template<> inline void vector<CDateAndTime>::resize(size_type n) { resize(n, CDateAndTime()); }
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
