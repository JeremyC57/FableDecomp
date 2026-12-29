// Behaviour test for 0x0045D125 std::vector<std::pair<unsigned long, CSoundPair> >::_M_allocate_and_copy<const std::pair<..>*>, linked with the row's
// object: a block for n elements, the range copied into it.
#include <cstdio>
#include <cstdlib>
#include <malloc.h>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
namespace std {
template <class T> class allocator;
template <class A, class B> struct pair { A first; B second; pair() { } pair(const pair& o) : first(o.first), second(o.second) { } };
struct __false_type { };
template <class T, class A = allocator<T> > class vector {
protected:
    template <class I> T* _M_allocate_and_copy(unsigned int n, I first, I last);
    T* _M_start; T* _M_finish; T* _M_end_of_storage;
};
}
class CSoundPair { public: long FirstSound, LastSound; };
typedef std::pair<unsigned long, CSoundPair> TValue;
static void Set(TValue& v, int k) { v.first = 10 + k; v.second.FirstSound = 100 + k; v.second.LastSound = 1000 + k; }
static bool Is(const TValue& v, int k) { return v.first == (unsigned long)(10 + k) && v.second.FirstSound == 100 + k && v.second.LastSound == 1000 + k; }
class CTest : public std::vector<TValue> {
public:
    TValue* Run(unsigned int n, const TValue* first, const TValue* last) { return _M_allocate_and_copy(n, first, last); }
};
int main()
{
    TValue src[4];
    for (int i = 0; i < 4; ++i) Set(src[i], i);
    CTest v;
    TValue* p = v.Run(5, src + 1, src + 4);
    CHECK(p != 0 && p != src && _msize(p) == 5 * sizeof(TValue));
    CHECK(Is(p[0], 1) && Is(p[1], 2) && Is(p[2], 3) && Is(src[1], 1) && Is(src[3], 3));
    std::free(p);
    p = v.Run(2, src, src);
    CHECK(p != 0 && _msize(p) == 2 * sizeof(TValue));
    std::free(p);
    CHECK(v.Run(0, src, src) == 0);
    CHECK(v.Run(0, src, src + 1) == 0);                              // no block: the element is not constructed
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0045d125_TEST PASS\n");
    return 0;
}
