// Behaviour test for 0x005F9F5A: std::vector<CDefPointer<const CHeroAbilityDef> >::operator=
// Growing takes a new block through _M_allocate_and_copy after which the old one is cleared; else the live pointers are assigned and the rest is destroyed or constructed. All sizes from 0 to 4 on both sides, and x = x.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };
struct Def { void** Table; long Refs; int Index; };
static Def g_def[8]; static void* g_defTable[4];
static void __fastcall Gone(Def* d) { char b[16]; sprintf(b, "gone%d", d->Index); Log(b); }
static void Wrong() { ++g_fails; printf("wrong slot\n"); exit(1); }
static void Defs(long refs) { g_defTable[0] = g_defTable[2] = g_defTable[3] = (void*)Wrong; g_defTable[1] = (void*)Gone; for (int i = 0; i < 8; ++i) { g_def[i].Table = g_defTable; g_def[i].Refs = refs; g_def[i].Index = i; } }

extern "C" Vec* __fastcall Function(Vec* self, void*, const Vec* x);
#pragma comment(linker, "/alternatename:@Function@12=??4?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@QAEAAV01@ABV01@@Z")
class CHeroAbilityDef; template<class T> class CDefPointer; typedef CDefPointer<const CHeroAbilityDef> DefP;
namespace std { struct __false_type { }; struct random_access_iterator_tag { };
template<class I, class O> O __fastcall __uninitialized_copy(I, I, O, const __false_type&);
template<class I, class O, class D> O __fastcall __copy(I, I, O, const random_access_iterator_tag&, D*);
template<class I> void __fastcall __destroy_aux(I, I, const __false_type&); }
static int g_copies; static void* g_target;
template<> DefP* __fastcall std::__uninitialized_copy(const DefP* first, const DefP* last, DefP* result, const std::__false_type& tag) { int size = (const char*)last - (const char*)first; ++g_copies; g_target = result; CHECK(&tag != 0); memcpy(result, first, size); return (DefP*)((char*)result + size); }
static char* g_from; static char* g_to; static int g_destroyed;
template<> void __fastcall std::__destroy_aux(DefP* first, DefP* last, const std::__false_type& tag) { ++g_destroyed; g_from = (char*)first; g_to = (char*)last; CHECK(&tag != 0); CHECK(g_frees == 0); }
static Def* g_new[8];
namespace std { template<class T> class allocator; template<class T, class A> class vector { protected: template<class I> T* _M_allocate_and_copy(unsigned int n, I first, I last); }; }
template<> template<> DefP* std::vector<DefP, std::allocator<DefP> >::_M_allocate_and_copy<const DefP*>(unsigned int n, const DefP* first, const DefP* last) { int size = (const char*)last - (const char*)first; CHECK(n == (unsigned int)size / 4); Log("allocate"); memcpy(g_new, first, size); return (DefP*)g_new; }
extern "C" void __fastcall Clear(Vec* self) { Log("clear"); }
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEXXZ=@Clear@4")
int main()
{
    for (int have = 0; have <= 4; ++have) for (int room = have; room <= 4; ++room) for (int n = 0; n <= 4; ++n) {
        Defs(3); Def* a[5]; Def* b[5]; int i; for (i = 0; i < 5; ++i) { a[i] = &g_def[i]; b[i] = i & 1 ? 0 : &g_def[4 + i / 2]; }
        Vec v = { (char*)a, (char*)(a + have), (char*)(a + room) }, x = { (char*)b, (char*)(b + n), (char*)(b + 5) }; Fresh(); g_copies = g_destroyed = 0;
        Poison(); CHECK(Function(&v, 0, &x) == &v); EXPECT(n > room ? "allocate clear " : "");
        CHECK(v.First == (n > room ? (char*)g_new : (char*)a) && v.Last == v.First + 4 * n && v.End == (n > room ? v.First + 4 * n : (char*)(a + room))); for (i = 0; i < n; ++i) CHECK(((Def**)v.First)[i] == b[i]);
        bool shrink = n <= room && have >= n, extend = n <= room && have < n; CHECK(g_destroyed == shrink && g_copies == extend); if (shrink) CHECK(g_from == (char*)(a + n) && g_to == (char*)(a + have)); if (extend) CHECK(g_target == a + have);
        CHECK(x.First == (char*)b && x.Last == (char*)(b + n)); int over = n > room ? 0 : have < n ? have : n; for (i = 0; i < 4; ++i) CHECK(g_def[i].Refs == (i < over ? 2 : 3));
    }
    Vec v = { (char*)0x10, (char*)0x20, (char*)0x30 }; g_copies = g_destroyed = 0; CHECK(Function(&v, 0, &v) == &v); EXPECT(""); CHECK(v.First == (char*)0x10 && v.Last == (char*)0x20 && g_copies + g_destroyed == 0);
    printf(g_fails ? "005f9f5a_TEST FAIL\n" : "005f9f5a_TEST PASS\n");
    return g_fails ? 1 : 0;
}
