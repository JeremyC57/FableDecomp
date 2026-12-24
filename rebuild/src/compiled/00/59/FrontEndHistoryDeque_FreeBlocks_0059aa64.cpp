// std::_Deque_base<NUISystem::CComponent*>::_M_destroy_nodes(_Map_pointer start, _Map_pointer finish) -- free every block
// Leaf: ?_M_destroy_nodes@?$_Deque_base@PAVCComponent@NUISystem@@V?$allocator@PAVCComponent@NUISystem@@@std@@@std@@IAEXPAPAPAVCComponent@NUISystem@@0@Z
// Retail: Fable.exe @ 0x0059AA64, 33 bytes, __thiscall `ret 8`: for each map slot in [start, finish) the block is
// released through allocator::deallocate, which is `if (p) free(p)` (CRT free import thunk 0x00BFEA14).
// The lone `ret` at 0x0059AA85 is a function of its own.
// Opt: size TU (`pop ecx` after the cdecl call; unrotated `jmp` to the loop test).
#pragma optimize("s", on)
#include <stddef.h>
extern "C" void __cdecl free(void* p);   // 0x00BFEA14 (import thunk)
namespace NUISystem { class CComponent; }
namespace std {
template <class T> class allocator {
public:
    void deallocate(T* p, size_t) { if (p) free(p); }
};
template <class T, class A = allocator<T> > class _Deque_base {
public:
    typedef T** _Map_pointer;
protected:
    void _M_destroy_nodes(_Map_pointer start, _Map_pointer finish);
public:
    allocator<T> _M_data_allocator;
};
template <class T, class A> void _Deque_base<T, A>::_M_destroy_nodes(_Map_pointer start, _Map_pointer finish)
{
    for (_Map_pointer n = start; n < finish; ++n)
        _M_data_allocator.deallocate(*n, 32);
}
template class _Deque_base<NUISystem::CComponent*>;
}
