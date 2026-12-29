// Behaviour test for 0x004706F6 std::vector<std::pair<unsigned long, CSoundPair> >::resize(n, value), linked with the row's object. erase and
// _M_fill_insert, which it calls, stand here and write down their calls.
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
    void resize(unsigned int n, const T& value);
    T* erase(T* first, T* last);
    void _M_fill_insert(T* position, unsigned int n, const T& value);
};
}
class CSoundPair { public: long FirstSound, LastSound; };
typedef std::pair<unsigned long, CSoundPair> TValue;
static void Set(TValue& v, int k) { v.first = 10 + k; v.second.FirstSound = 100 + k; v.second.LastSound = 1000 + k; }
static bool Is(const TValue& v, int k) { return v.first == (unsigned long)(10 + k) && v.second.FirstSound == 100 + k && v.second.LastSound == 1000 + k; }
static int g_erases = 0, g_inserts = 0; static const void *g_this = 0, *g_a = 0, *g_b = 0; static unsigned int g_n = 0;
namespace std {
template <class T, class A> T* vector<T, A>::erase(T* first, T* last) { ++g_erases; g_this = this; g_a = first; g_b = last; return first; }
template <class T, class A> void vector<T, A>::_M_fill_insert(T* position, unsigned int n, const T& value) { ++g_inserts; g_this = this; g_a = position; g_n = n; g_b = &value; }
template TValue* vector<TValue>::erase(TValue*, TValue*);
template void vector<TValue>::_M_fill_insert(TValue*, unsigned int, const TValue&);
}
int main()
{
    TValue data[8], value;
    std::vector<TValue> v; v._M_start = data; v._M_finish = data + 4; v._M_end_of_storage = data + 6;
    v.resize(1, value);
    CHECK(g_erases == 1 && g_inserts == 0 && g_this == &v && g_a == data + 1 && g_b == data + 4);
    v.resize(7, value);
    CHECK(g_erases == 1 && g_inserts == 1 && g_this == &v && g_a == data + 4 && g_n == 3 && g_b == &value);
    v.resize(4, value);
    CHECK(g_erases == 1 && g_inserts == 2 && g_a == data + 4 && g_n == 0 && g_b == &value);
    v.resize(3, value);
    CHECK(g_erases == 2 && g_a == data + 3 && g_b == data + 4);
    CHECK(v._M_start == data && v._M_finish == data + 4 && v._M_end_of_storage == data + 6);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("004706f6_TEST PASS\n");
    return 0;
}
