#ifndef FABLE_STLPORT_VECTOR_CCHARSTRING_GROW_SPEED_H
#define FABLE_STLPORT_VECTOR_CCHARSTRING_GROW_SPEED_H
// std::vector<CCharString>'s destructor 0x00414EA0, push_back 0x0044BFF0, _M_insert_overflow 0x00433530 and _M_clear 0x00433040 as Fable.exe holds them: speed code,
// for a unit that is compiled for size (rows 0x00597228, 0x005F6E40). VC7.1 gives a member template the mode at the end of the file, an explicit specialization the mode
// at its definition. The text is that of stlport/fable_containers.h with the destructor loop of _M_clear written out.
// Include it after the row's defines and before its optimize("s", on). Fidelity: scaffolding, not retail: which unit a pick-any copy came from is a link-order fact.
// Inline-budget: FABLE_FORCEINLINE on the CCharString element copy, only for a unit with the __fastcall copy (row 0x005F6E40) -- 0x00433530 expands both
//   copies; plain inline leaves two calls there. Units without that switch (row 0x00597228) need no control.
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#include "../fable_string.h"
#ifdef _MSC_VER
#pragma optimize("ty", on)
#endif
namespace std {
#ifdef FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
template<> FABLE_FORCEINLINE CCharString* FABLE_FASTCALL __uninitialized_copy(CCharString* first, CCharString* last, CCharString* result, const __false_type&)
{
    CCharString* cur = result;
    for (; first != last; ++first, ++cur)
        _Construct(&*cur, *first);
    return cur;
}
#endif
template<> inline vector<CCharString>::~vector()
{
    for (iterator p = this->_M_start, e = this->_M_finish; p != e; ++p)
        p->~CCharString();
}
template<> inline void vector<CCharString>::_M_clear()
{
    for (iterator e = this->_M_finish, p = this->_M_start; p != e; ++p)
        p->~CCharString();
    if (this->_M_start != 0)
        free(this->_M_start);
}
template<> inline void vector<CCharString>::_M_insert_overflow(iterator position, const CCharString& x, const __false_type&, size_type fillLength, bool atEnd)
{
    const size_type oldSize = size();
    const size_type len = oldSize + (max)(oldSize, fillLength);
    iterator newStart = this->_M_end_of_storage.allocate(len);
    iterator newFinish = newStart;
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
template<> inline void vector<CCharString>::push_back(const CCharString& x)
{
    if (this->_M_finish != this->_M_end_of_storage._M_data) {
        _Construct(this->_M_finish, x);
        ++this->_M_finish;
    } else
        _M_insert_overflow(this->_M_finish, x, _IsPODType(), 1, true);
}
}
#ifdef _MSC_VER
#pragma optimize("", on)
#endif
#endif
