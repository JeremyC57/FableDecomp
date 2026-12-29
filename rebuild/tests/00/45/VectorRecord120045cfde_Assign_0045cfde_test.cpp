// Behaviour test for 0x0045CFDE std::vector<std::pair<unsigned long, CSoundPair> >::operator=, linked with the row's object. _M_allocate_and_copy
// and _M_clear, which it calls, stand here and write down their calls.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
namespace std {
template <class T> class allocator;
template <class A, class B> struct pair { A first; B second; pair() { } pair(const pair& o) : first(o.first), second(o.second) { } };
struct __false_type { };
template <class T, class A = allocator<T> > class vector {
public:
    T* _M_start; T* _M_finish; T* _M_end_of_storage;
    vector& operator=(const vector& other);
protected:
    void _M_clear();
    template <class I> T* _M_allocate_and_copy(unsigned int n, I first, I last);
};
}
class CSoundPair { public: long FirstSound, LastSound; };
typedef std::pair<unsigned long, CSoundPair> TValue;
static void Set(TValue& v, int k) { v.first = 10 + k; v.second.FirstSound = 100 + k; v.second.LastSound = 1000 + k; }
static bool Is(const TValue& v, int k) { return v.first == (unsigned long)(10 + k) && v.second.FirstSound == 100 + k && v.second.LastSound == 1000 + k; }
static TValue g_block[8]; static int g_allocs = 0, g_clears = 0; static unsigned int g_n = 0; static const void *g_first = 0, *g_last = 0, *g_cleared = 0;
namespace std {
template <class T, class A> void vector<T, A>::_M_clear() { ++g_clears; g_cleared = _M_start; CHECK(g_allocs == g_clears); }
template <class T, class A> template <class I> T* vector<T, A>::_M_allocate_and_copy(unsigned int n, I first, I last)
{
    ++g_allocs; g_n = n; g_first = first; g_last = last;
    for (T* p = g_block; first != last; ++first, ++p) *p = *first;
    return g_block;
}
template void vector<TValue>::_M_clear();
template TValue* vector<TValue>::_M_allocate_and_copy<const TValue*>(unsigned int, const TValue*, const TValue*);
}
int main()
{
    TValue src[6], dst[6];
    int i;
    for (i = 0; i < 6; ++i) { Set(src[i], i); Set(dst[i], 50 + i); }
    std::vector<TValue> s, d;
    s._M_start = src; s._M_finish = src + 3; s._M_end_of_storage = src + 6;
    d._M_start = dst; d._M_finish = dst + 1; d._M_end_of_storage = dst + 2;
    std::vector<TValue>* r = &(d = d);                               // itself: nothing happens
    CHECK(r == &d && g_allocs == 0 && g_clears == 0 && d._M_finish == dst + 1 && Is(dst[0], 50));
    r = &(d = s);                                                    // three elements into a capacity of two: a new block
    CHECK(r == &d && g_allocs == 1 && g_clears == 1 && g_n == 3 && g_first == src && g_last == src + 3 && g_cleared == dst);
    CHECK(d._M_start == g_block && d._M_finish == g_block + 3 && d._M_end_of_storage == g_block + 3 && Is(g_block[2], 2) && Is(dst[0], 50));
    d._M_start = dst; d._M_finish = dst + 4; d._M_end_of_storage = dst + 5;
    r = &(d = s);                                                    // fewer than before: copied over
    CHECK(r == &d && g_allocs == 1 && d._M_start == dst && d._M_finish == dst + 3 && d._M_end_of_storage == dst + 5);
    CHECK(Is(dst[0], 0) && Is(dst[1], 1) && Is(dst[2], 2) && Is(dst[3], 53));
    for (i = 0; i < 6; ++i) Set(dst[i], 50 + i);
    d._M_finish = dst + 2; s._M_start = src + 1; s._M_finish = src + 5;
    r = &(d = s);                                                    // more than before, inside the capacity: copied and constructed
    CHECK(r == &d && g_allocs == 1 && d._M_start == dst && d._M_finish == dst + 4 && d._M_end_of_storage == dst + 5);
    CHECK(Is(dst[0], 1) && Is(dst[1], 2) && Is(dst[2], 3) && Is(dst[3], 4) && Is(dst[4], 54));
    s._M_finish = s._M_start;
    r = &(d = s);                                                    // an empty source
    CHECK(r == &d && g_allocs == 1 && d._M_start == dst && d._M_finish == dst && Is(dst[0], 1));
    CHECK(Is(src[0], 0) && Is(src[4], 4) && g_clears == 1);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("0045cfde_TEST PASS\n");
    return 0;
}
