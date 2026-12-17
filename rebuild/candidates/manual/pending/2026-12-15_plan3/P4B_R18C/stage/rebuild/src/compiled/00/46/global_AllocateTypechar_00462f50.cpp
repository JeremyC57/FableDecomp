#pragma optimize("s",on)
// Leaf: _AllocateType_char_462f50@12
#include "rebuild_abi.h"

// 0x00462f50  AllocateType<char>  (CSimpleMemoryPool)
// Free function; retail cleans 12 bytes (ret 0xc). Three stack params.
// If count != 0, calls an allocator (cdecl, 1 arg) -> esi. Then a
// __fastcall construct/init helper is invoked with (ecx=p2, edx=p3, esi, &local).
// Returns esi (the allocated block, or null).

extern "C" void* __cdecl malloc(unsigned int size);   // 0x00BFEA0E (MSVCR71)
// Callee 0x00462F1F: STLport 4.6 std::__uninitialized_copy<const bool*, bool*>(..., const __true_type&) (__fastcall; the landed
//   row 0x00462E78 binds the same spelling); the tag reference is the address of the uninitialised local byte.
namespace std {
struct __true_type { };
template <class _InputIter, class _ForwardIter>
_ForwardIter FABLE_FASTCALL __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __true_type&);
}

extern "C" void* FABLE_STDCALL AllocateType_char_462f50(fable_u32 count, void* p2, void* p3)
{
    char localByte;
    void* mem = 0;
    if (count != 0)
    {
        mem = ((void*)(malloc(count)));
    }
    std::__uninitialized_copy((const bool*)p2, (const bool*)p3, (bool*)mem, *(const std::__true_type*)&localByte);
    return mem;
}