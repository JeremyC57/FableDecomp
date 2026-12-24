#include "rebuild_abi.h"
#include <cstdio>
#include <cstdlib>

// The allocator is the CRT's malloc (0x00BFEA0E); a static-CRT link cannot replace it, so the test checks the
// real block and records what the init helper received.
static void* g_initMem = (void*)1; static void* g_initP2 = 0; static void* g_initP3 = 0; static int g_initCalls = 0;
// The callee is STLport std::__uninitialized_copy<const bool*, bool*>(..., const __true_type&) (0x00462F1F): the test supplies it.
namespace std {
struct __true_type { };
template <class _InputIter, class _ForwardIter>
_ForwardIter FABLE_FASTCALL __uninitialized_copy(_InputIter __first, _InputIter __last, _ForwardIter __result, const __true_type&);
template <> bool* FABLE_FASTCALL __uninitialized_copy<const bool*, bool*>(const bool* p2, const bool* p3, bool* mem, const __true_type&)
{
    g_initP2 = (void*)p2; g_initP3 = (void*)p3; g_initMem = mem; ++g_initCalls; return mem;
}
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector {
protected:
    template <class _ForwardIter> T* _M_allocate_and_copy(unsigned int n, _ForwardIter first, _ForwardIter last);   // the row
};
}
struct CBoolVectorProbe : std::vector<bool> {   // the row's function is a protected member
    void* AllocateAndCopy(unsigned int count, const void* p2, const void* p3) { return _M_allocate_and_copy(count, (const bool*)p2, (const bool*)p3); }
};

int main()
{
    CBoolVectorProbe probe;
    void* r1 = probe.AllocateAndCopy(4, (void*)0x1, (void*)0x2); // count!=0 -> malloc'd block
    int ok1 = r1 != 0 && g_initMem == r1 && g_initP2 == (void*)0x1 && g_initP3 == (void*)0x2;
    void* r0 = probe.AllocateAndCopy(0, (void*)0x1, (void*)0x2); // count==0 -> null, init still runs
    int ok0 = r0 == 0 && g_initMem == 0 && g_initCalls == 2;
    std::free(r1);
    if (ok1 && ok0)
        printf("OK_462f50_ALLOC\n");
    else
        printf("FAIL_462f50\n");
    return 0;
}
