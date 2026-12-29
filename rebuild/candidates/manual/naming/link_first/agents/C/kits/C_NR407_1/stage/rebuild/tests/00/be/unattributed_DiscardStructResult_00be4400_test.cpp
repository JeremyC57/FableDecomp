// Behaviour test for 0x00BE4400 CArray<CTVertexLandscapeBackground>::push_back(), linked with the row's object: a new vertex goes to push_back(const
// CTVertexLandscapeBackground&) of its vector, once. That function stands here.
#include <cstdio>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
class CTVertexLandscapeBackground { public: long Values[6]; };
namespace std {
template <class T> class allocator;
template <class T, class A = allocator<T> > class vector { public: T* _M_start; T* _M_finish; T* _M_end_of_storage; void push_back(const T& value); };
}
template <class T> class CArray : public std::vector<T> { public: void push_back(); };
static int g_calls = 0; static const void *g_this = 0, *g_value = 0;
namespace std {
template <class T, class A> void vector<T, A>::push_back(const T& value)
{
    ++g_calls; g_this = this; g_value = &value;
    for (int i = 0; i < 6; ++i) const_cast<T&>(value).Values[i] = -1;          // the vertex is the caller's own: 24 bytes that may be written
}
template void vector<CTVertexLandscapeBackground>::push_back(const CTVertexLandscapeBackground&);     // 0x00BE4380
}
static void Run(CArray<CTVertexLandscapeBackground>& v)
{
    long before[4] = { 1, 2, 3, 4 };
    v.push_back();
    CHECK(before[0] == 1 && before[1] == 2 && before[2] == 3 && before[3] == 4);
    CHECK((unsigned)((char*)before - (char*)g_value) < 0x1000);      // the vertex stands on the stack
}
int main()
{
    CArray<CTVertexLandscapeBackground> v; v._M_start = v._M_finish = v._M_end_of_storage = 0;
    Run(v); CHECK(g_calls == 1 && g_this == &v);
    Run(v); CHECK(g_calls == 2 && g_this == &v); CHECK(v._M_start == 0 && v._M_finish == 0 && v._M_end_of_storage == 0);
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00be4400_TEST PASS\n");
    return 0;
}
