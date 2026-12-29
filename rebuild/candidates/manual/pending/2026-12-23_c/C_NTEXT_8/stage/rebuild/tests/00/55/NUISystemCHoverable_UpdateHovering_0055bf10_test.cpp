// Behaviour test of 0x0055BF10, run on the object of the row: not while the state is restored or the event is not watched; the box is the cursor's; coming under the mouse takes the place of those in a higher layer and joins the list, leaving it ends it
#define ROW "0055bf10"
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
static void* g_manager; static unsigned char g_watch; static bool g_any;
static unsigned char __fastcall Watch(void* self, int, long event) { Did('w', (long)self, event); return g_watch; }
static void __fastcall On(SItem* s, int) { Did('n', (long)s, ((char*)s)[0x160]); }
static void __fastcall Off(SItem* s, int) { Did('f', (long)s, ((char*)s)[0x160]); }
static void __fastcall Out(SItem* s, int) { Did('o', (long)s, ((char*)s)[0x160]); }
static float* __fastcall Place(void*, int, float* out) { out[0] = 10.9f; out[1] = 20.2f; return out; }
static float* __fastcall Size(void*, int, float* out) { out[0] = 3.0f; out[1] = 4.0f; return out; }
namespace NUISystem { class CHoverable; }
namespace std { template <class> class allocator; }
namespace std { template <class> class allocator; template <class T, class A = allocator<T> > class list; }
class C2DBoxI;
namespace NUISystem { class CComponent; }
namespace NUISystem { class CManager; }
namespace NUISystem { class CHoverable { protected: virtual void UpdateHovering(); protected: static bool __fastcall GIsAnyAlreadyHovered(C2DBoxI & a0, NUISystem::CComponent * a1); protected: static std::list<NUISystem::CHoverable *, std::allocator<NUISystem::CHoverable *> > GAlreadyHovered;  friend int __cdecl ::main(); }; }
namespace std { template<> class list<NUISystem::CHoverable *, std::allocator<NUISystem::CHoverable *> > {  public: long* Node;  friend int __cdecl ::main(); }; }
namespace NUISystem { class CManager { public: static NUISystem::CManager * __fastcall GetInstance();  friend int __cdecl ::main(); }; }
std::list<NUISystem::CHoverable *, std::allocator<NUISystem::CHoverable *> > NUISystem::CHoverable::GAlreadyHovered;
bool __fastcall NUISystem::CHoverable::GIsAnyAlreadyHovered(C2DBoxI & a0, NUISystem::CComponent * a1) { Did('g', (long)a1, ((const long*)&a0)[0], ((const long*)&a0)[3]); return g_any; }
NUISystem::CManager * __fastcall NUISystem::CManager::GetInstance() { return (NUISystem::CManager*)g_manager; }
int main()
{
    Slots(); static SItem me, other; long head[3], node[3]; static long manager[0xc0 / 4]; static void* cursor[24]; void* cursorObject = cursor; NUISystem::CHoverable* p = (NUISystem::CHoverable*)&me; long self = (long)&me, his = (long)&other; char* on = (char*)&me + 0x160;
    g_slots[133] = (void*)Out; g_slots[143] = (void*)On; g_slots[144] = (void*)Off; g_observer[2] = (void*)Watch; cursor[16] = (void*)Place; cursor[23] = (void*)Size; g_manager = manager; *(long**)&NUISystem::CHoverable::GAlreadyHovered = head; head[0] = head[1] = (long)head;
#define RUN p->CHoverable::UpdateHovering()
    Item(me, 3, 1, 1); ((char*)manager)[0xa4] = 1; RUN; END; ((char*)manager)[0xa4] = 0; RUN; WAS 'w', self + 4, 25); END; g_watch = 1; manager[0xb8 / 4] = (long)&cursorObject; me.A[0x108 / 4] = 0; RUN; WAS 'w', self + 4, 25); END;
    CHECK(g_box[0] == 10 && g_box[1] == 20 && g_box[2] == 13 && g_box[3] == 24 && !*on); me.A[0x108 / 4] = 1; g_any = true; RUN; WAS 'w', self + 4, 25); WAS 'g', self, 10, 24); END; CHECK(!*on && head[0] == (long)head); g_any = false;
    Item(other, 4, 1, 1); ((char*)&other)[0x160] = 1; node[0] = node[1] = (long)head; node[2] = his; head[0] = head[1] = (long)node;
    RUN; WAS 'w', self + 4, 25); WAS 'g', self, 10, 24); WAS 'f', his, 1); WAS 'o', his, 0); WAS 'n', self, 0); WAS 'o', self, 1); END; CHECK(*on == 1 && node[0] != (long)head && ((long*)node[0])[2] == self && ((long*)node[0])[0] == (long)head && head[1] == node[0]);
    RUN; WAS 'w', self + 4, 25); END; me.A[0x108 / 4] = 0; RUN; WAS 'w', self + 4, 25); WAS 'f', self, 1); WAS 'o', self, 0); END; CHECK(!*on);
    static const struct { long Layer, Click, Over, Mine; } c[] = { { 3, 1, 1, 1 }, { 4, 0, 1, 1 }, { 4, 1, 0, 1 }, { 4, 1, 1, 0 } };
    for (int i = 0; i < 4; ++i) { node[0] = (long)head; head[1] = (long)node; Item(other, c[i].Layer, c[i].Click, c[i].Over); ((char*)&other)[0x160] = 1; Item(me, 3, c[i].Mine, 1); RUN; WAS 'w', self + 4, 25); WAS 'g', self, 10, 24); WAS 'n', self, 0); WAS 'o', self, 1); END; CHECK(((char*)&other)[0x160] == 1); }
    if (g_bad) { printf("0055bf10 FAIL\n"); return 1; }
    printf("0055bf10_TEST PASS\n");
    return 0;
}
