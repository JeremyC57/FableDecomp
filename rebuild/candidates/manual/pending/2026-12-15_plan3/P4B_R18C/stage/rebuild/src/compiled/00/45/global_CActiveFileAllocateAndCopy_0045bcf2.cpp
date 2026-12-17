// Leaf: ?CActiveFile_AllocateAndCopy@@YGPAXHHH@Z
#pragma optimize("s",on)
#include <stdlib.h>

// Callee 0x0045BCC1: STLport 4.6 std::__uninitialized_copy<const unsigned long*, unsigned long*>(..., const __true_type&) (__fastcall;
//   the landed row 0x0045BC09 binds the same spelling); the tag reference is the byte at &elementCount + 3.
namespace std {
struct __true_type { };
template <class _InputIter, class _ForwardIter>
_ForwardIter __fastcall __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __true_type&);
}

#pragma optimize("y", off)
void* __stdcall CActiveFile_AllocateAndCopy(int elementCount, int first, int last)
{
    void* buffer;
    if (elementCount != 0) {
        buffer = malloc(elementCount << 2);
    } else {
        buffer = 0;
    }
    std::__uninitialized_copy((const unsigned long*)first, (const unsigned long*)last, (unsigned long*)buffer,
                              *(const std::__true_type*)((const char*)&elementCount + 3));
    return buffer;
}
#pragma optimize("y", on)