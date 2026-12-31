// Behaviour test for 0x0045BCF2 vector<unsigned long>::_M_allocate_and_copy(n, first, last): links the row's object; the row and its callees are bound by their linker names.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static int g_copies; static const unsigned long *g_first, *g_last; static unsigned long* g_result; static const void* g_tag;
namespace std {
struct __true_type {};
template<class T> class allocator {};
template<class T, class A = allocator<T> > class vector { public: T* s; T* f; T* e;
    T* call(unsigned n, const T* a, const T* b) { return _M_allocate_and_copy(n, a, b); }
protected: template<class I> T* _M_allocate_and_copy(unsigned n, I first, I last); };
template<class I, class O> O __fastcall __uninitialized_copy(I first, I last, O result, const __true_type& tag)
{ ++g_copies; g_first = first; g_last = last; g_result = result; g_tag = &tag; for (; first != last; ++first, ++result) *result = *first; return result; }
template unsigned long* __fastcall __uninitialized_copy<const unsigned long*, unsigned long*>(const unsigned long*, const unsigned long*, unsigned long*, const __true_type&);
}

int main()
{
    unsigned long from[8]; for (int i = 0; i < 8; ++i) from[i] = 100 + i;
    for (unsigned n = 0; n <= 8; ++n) for (unsigned k = 0; k <= n; ++k) {
        ++g_case; std::vector<unsigned long> v; v.s = (unsigned long*)1; v.f = (unsigned long*)2; v.e = (unsigned long*)3; g_copies = 0; g_tag = 0;
        unsigned long* r = v.call(n, from, from + k);
        CHECK(g_copies == 1 && g_first == from && g_last == from + k && g_result == r && g_tag);
        CHECK(n ? r != 0 && _msize(r) == n * 4 : r == 0);
        for (unsigned j = 0; j < k; ++j) CHECK(r[j] == 100 + j);
        CHECK(v.s == (unsigned long*)1 && v.f == (unsigned long*)2 && v.e == (unsigned long*)3);
        free(r);
    }
    puts("CACTIVEFILE_ALLOC_COPY_PASS");
    return 0;
}
