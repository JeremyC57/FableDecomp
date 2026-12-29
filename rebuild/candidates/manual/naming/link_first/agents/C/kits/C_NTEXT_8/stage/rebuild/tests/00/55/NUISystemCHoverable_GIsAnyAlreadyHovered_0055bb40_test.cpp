// Behaviour test of 0x0055BB40, run on the object of the row: both clickable: one under the mouse counts when its layer is not above; else only one of the same layer
#define ROW "0055bb40"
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
static void* g_slots[160], *g_observer[4]; static void __fastcall Bad(void* self, int) { CHECK(!"slot"); }
struct SItem { long A[0x170 / 4]; }; static SItem* g_over[4]; static long g_box[4];
static long __fastcall Layer(SItem* s, int) { return s->A[0x100 / 4]; }
static unsigned char __fastcall Click(SItem* s, int) { return (unsigned char)s->A[0x104 / 4]; }
static unsigned char __fastcall Over(SItem* s, int, const long* box) { memcpy(g_box, box, 16); return (unsigned char)s->A[0x108 / 4]; }
static void Slots() { int i; for (i = 0; i < 160; ++i) g_slots[i] = (void*)Bad; for (i = 0; i < 4; ++i) g_observer[i] = (void*)Bad; g_slots[129] = (void*)Layer; g_slots[132] = (void*)Click; g_slots[142] = (void*)Over; }
static void Item(SItem& s, long layer, long click, long over) { memset(&s, 0, sizeof s); s.A[0] = (long)g_slots; s.A[1] = (long)g_observer; s.A[0x100 / 4] = layer; s.A[0x104 / 4] = click; s.A[0x108 / 4] = over; }
namespace NUISystem { class CHoverable; }
class C2DBoxI;
namespace NUISystem { class CComponent; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
namespace NUISystem { class CHoverable { protected: static bool __fastcall GIsAnyAlreadyHovered(C2DBoxI & a0, NUISystem::CComponent * a1); protected: static std::list<NUISystem::CHoverable *, std::allocator<NUISystem::CHoverable *> > GAlreadyHovered;  friend int __cdecl ::main(); }; }
namespace std { template<> class list<NUISystem::CHoverable *, std::allocator<NUISystem::CHoverable *> > {  public: long* Node;  friend int __cdecl ::main(); }; }
std::list<NUISystem::CHoverable *, std::allocator<NUISystem::CHoverable *> > NUISystem::CHoverable::GAlreadyHovered;
int main()
{
    Slots(); static SItem me, other[2]; long head[3], node[2][3]; C2DBoxI& box = *(C2DBoxI*)g_box; *(long**)&NUISystem::CHoverable::GAlreadyHovered = head; head[0] = head[1] = (long)head;
#define ASK NUISystem::CHoverable::GIsAnyAlreadyHovered(box, (NUISystem::CComponent*)&me)
    Item(me, 5, 1, 0); CHECK(!ASK); node[0][0] = (long)node[1]; node[1][0] = (long)head; node[0][1] = (long)head; node[1][1] = (long)node[0]; node[0][2] = (long)&other[0]; node[1][2] = (long)&other[1]; head[0] = (long)node[0]; head[1] = (long)node[1];
    static const struct { long Layer, Mine, His, Over; int Want; } c[] = { { 5, 1, 1, 1, 1 }, { 4, 1, 1, 1, 1 }, { 6, 1, 1, 1, 0 }, { 5, 1, 1, 0, 0 }, { 5, 0, 1, 1, 1 }, { 5, 1, 0, 1, 1 }, { 4, 0, 1, 1, 0 }, { 4, 1, 0, 1, 0 }, { 6, 0, 0, 1, 0 }, { 5, 0, 0, 0, 0 } };
    for (int k = 0; k < 2; ++k) for (int i = 0; i < 10; ++i) { Item(me, 5, c[i].Mine, 0); Item(other[1 - k], 5, 1, 0); Item(other[k], c[i].Layer, c[i].His, c[i].Over); bool got = ASK; if (got != (c[i].Want != 0)) { CHECK(!"answer"); printf("case %d %d\n", k, i); } }
    if (g_bad) { printf("0055bb40 FAIL\n"); return 1; }
    printf("0055bb40_TEST PASS\n");
    return 0;
}
