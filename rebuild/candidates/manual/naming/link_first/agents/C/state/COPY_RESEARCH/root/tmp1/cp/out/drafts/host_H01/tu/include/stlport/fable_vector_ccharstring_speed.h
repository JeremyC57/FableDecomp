#ifndef FABLE_STLPORT_VECTOR_CCHARSTRING_SPEED_H
#define FABLE_STLPORT_VECTOR_CCHARSTRING_SPEED_H
// Fidelity: scaffolding, not retail. The std::vector<CCharString> members that a size unit calls, each in the optimize setting of its
// home in Fable.exe. A template member takes the setting of its unit, an explicit specialization the one at its definition. The bodies are
// STLport's (fable_containers.h); erase has its copy loop written out, the text of its landed row 0x0043336A. They stay visible, because a caller that sees only declarations keeps the vector's frame slot for itself
// (CTCInventory::OpenPCOptionsMenu 0x0058AF10: frame 0xEC, Fable.exe has 0xE4).
// Use: #define FABLE_RETAIL_STLP_STRING_ERASE_RANGE_ABI (the range _Destroy is __fastcall) before the first include of fable_containers.h, and
// include this file before the unit uses a vector<CCharString>. It ends in optimize("s", on), so it is for size units only.
#ifndef FABLE_RETAIL_STLP_STRING_ERASE_RANGE_ABI
#error fable_vector_ccharstring_speed.h needs FABLE_RETAIL_STLP_STRING_ERASE_RANGE_ABI
#endif
#include "stlport/fable_containers.h"
#include "fable_string.h"
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
namespace std {
template<> inline void FABLE_FASTCALL _Destroy(CCharString* first, CCharString* last)                 // 0x00414E00
{
    for (; first != last; ++first)
        _Destroy(first);
}
template<> inline vector<CCharString>::~vector()                                                      // 0x00414EA0
{
    _Destroy(this->_M_start, this->_M_finish);
}
template<> inline void vector<CCharString>::_M_clear()                                                // 0x00433040
{
    _Destroy(this->_M_start, this->_M_finish);
    this->_M_end_of_storage.deallocate(this->_M_start, this->_M_end_of_storage._M_data - this->_M_start);
}
template<> inline void vector<CCharString>::_M_insert_overflow(iterator position, const CCharString& x, const __false_type&,
                                                               size_type fillLength, bool atEnd)      // 0x00433530
{
    const size_type oldSize = size();
    const size_type len = oldSize + (max)(oldSize, fillLength);
    CCharString* newStart = this->_M_end_of_storage.allocate(len);
    CCharString* newFinish = newStart;
    newFinish = __uninitialized_copy(this->_M_start, position, newStart, __false_type());
    if (fillLength == 1) {
        _Construct(newFinish, x);
        ++newFinish;
    } else
        newFinish = __uninitialized_fill_n(newFinish, fillLength, x, __false_type());
    if (!atEnd)
        newFinish = __uninitialized_copy(position, this->_M_finish, newFinish, __false_type());
    _M_clear();
    _M_set(newStart, newFinish, newStart + len);
}
template<> inline void vector<CCharString>::push_back(const CCharString& x)                           // 0x0044BFF0
{
    if (this->_M_finish != this->_M_end_of_storage._M_data) {
        _Construct(this->_M_finish, x);
        ++this->_M_finish;
    } else {
        _M_insert_overflow(this->_M_finish, x, _IsPODType(), 1, true);
    }
}
}
#ifdef _MSC_VER
#pragma optimize("s", on)
#endif
namespace std {
template<> inline CCharString* vector<CCharString>::erase(CCharString* first, CCharString* last)      // 0x0043336A, size code
{
    CCharString* source = last;
    CCharString* result = first;
    for (ptrdiff_t count = this->_M_finish - source; count > 0; --count) {
        *result = *source;
        ++source;
        ++result;
    }
    _Destroy(result, this->_M_finish);
    this->_M_finish = result;
    return first;
}
}
#endif
