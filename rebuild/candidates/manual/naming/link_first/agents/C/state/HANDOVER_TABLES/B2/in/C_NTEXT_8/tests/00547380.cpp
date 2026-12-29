// Behaviour test of 0x00547380, run on the object of the row: the time of a finished change is kept; after the time of its state the next state, or a random one, is set
#define ROW "00547380"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
static void* g_table[143]; static bool g_changed, g_random; static long g_found;
static bool __fastcall Changed(void* self, int) { Did('?', (long)self); return g_changed; }
static bool __fastcall Random(void* self, int) { Did('r', (long)self); return g_random; }
static void __fastcall Change(void* self, int, unsigned long state) { Did('s', (long)self, state); }
namespace NUISystem { class CSwappingStateComponent; }
namespace std { template <class, class> struct pair; }
class CIsStateSwapping;
namespace std { struct random_access_iterator_tag; }
namespace NUISystem { class CChangingStateComponent; }
namespace NUISystem { class CSwappingStateComponent { public: virtual void Update(float a0);  friend int __cdecl ::main(); }; }
class CIsStateSwapping {  public: long v; friend int __cdecl ::main(); };
namespace NUISystem { class CChangingStateComponent { public: virtual void Update(float a0);  friend int __cdecl ::main(); }; }
namespace std { template <class A0, class A1> std::pair<unsigned long, float> * __fastcall __find_if(std::pair<unsigned long, float> * a0, std::pair<unsigned long, float> * a1, CIsStateSwapping a2, std::random_access_iterator_tag const & a3); }
namespace std { template<> std::pair<unsigned long, float> * __fastcall __find_if<std::pair<unsigned long, float> *, CIsStateSwapping>(std::pair<unsigned long, float> * a0, std::pair<unsigned long, float> * a1, CIsStateSwapping a2, std::random_access_iterator_tag const & a3) { Did('f', (long)a0, (long)a1, a2.v); return (std::pair<unsigned long, float>*)g_found; } }
unsigned long __fastcall GFRandomNoRepeat(unsigned long a0, unsigned long a1, unsigned long * a2) { Did('n', a0, a1, (long)a2); return 2; }
void NUISystem::CChangingStateComponent::Update(float a0) { Did('u', (long)this, *(long*)&a0); }
int main()
{
    static long m[0x170 / 4]; long states[3][2] = { { 7, 0 }, { 8, 0 }, { 9, 0 } }; NUISystem::CSwappingStateComponent* p = (NUISystem::CSwappingStateComponent*)m; const long self = (long)m;
    F(states, 4) = 2.0f; F(states, 12) = 0.5f; F(states, 20) = 2.0f; g_table[137] = (void*)Changed; g_table[142] = (void*)Random; g_table[48] = (void*)Change; m[0] = (long)g_table; long& state = m[0x144 / 4]; long& target = m[0x148 / 4]; m[0x15c / 4] = (long)states; m[0x160 / 4] = (long)(states + 3);
    float& now = F(m, 0x30); float& last = F(m, 0x168);
#define UPDATE p->NUISystem::CSwappingStateComponent::Update(0.5f); WAS 'u', self, 0x3f000000); WAS '?', self)
    g_changed = true; now = 5.0f; last = 1.0f; state = 8; UPDATE; END; CHECK(last == 5.0f); state = 6; now = 6.0f; UPDATE; END; CHECK(last == 5.0f); state = 9; UPDATE; END; CHECK(last == 6.0f); m[0x160 / 4] = (long)states; state = 7; now = 7.0f; UPDATE; END; CHECK(last == 6.0f); m[0x160 / 4] = (long)(states + 3);
    g_changed = false; state = 7; target = 8; last = 0; UPDATE; END;                                                                                 // still on its way
    target = 7; g_found = (long)(states + 3); UPDATE; WAS 'f', (long)states, (long)(states + 3), 7); END;                                             // no such state in the list
    g_found = (long)states; now = 3.5f; last = 2.0f; UPDATE; WAS 'f', (long)states, (long)(states + 3), 7); END; CHECK(last == 2.0f);                 // 1.5 of 2 gone
    now = 4.0f; UPDATE; WAS 'f', (long)states, (long)(states + 3), 7); WAS 'r', self); WAS 's', self, 8); END; CHECK(last == 4.0f);
    g_found = (long)(states + 2); state = target = 9; now = 9.0f; UPDATE; WAS 'f', (long)states, (long)(states + 3), 9); WAS 'r', self); WAS 's', self, 7); END; CHECK(last == 9.0f);
    g_random = true; g_found = (long)(states + 1); state = target = 8; now = 9.5f; UPDATE; WAS 'f', (long)states, (long)(states + 3), 8); WAS 'r', self); WAS 'n', 3, 8, self + 0x16c); WAS 's', self, 9); END; CHECK(last == 9.5f);
    if (g_bad) { printf("00547380 FAIL\n"); return 1; }
    printf("00547380_TEST PASS\n");
    return 0;
}
