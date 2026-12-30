// Behaviour test for 0x00709660: std::vector<vector<CModifierEntry> >::operator=
// Growing takes a new block, then clears the old one; else live lists are assigned and the rest is freed or constructed. All sizes from 0 to 4 on both sides, and x = x.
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
class CTCHeroAttachableAppearanceModifiers { public: class CModifierEntry; }; namespace std { struct __false_type { }; struct random_access_iterator_tag { }; template<class T> class allocator; template<class T, class A> class vector { public: void* First; void* Last; void* End; protected: template<class I> T* _M_allocate_and_copy(unsigned int n, I first, I last); }; }
typedef std::vector<CTCHeroAttachableAppearanceModifiers::CModifierEntry, std::allocator<CTCHeroAttachableAppearanceModifiers::CModifierEntry> > Inner;

extern "C" Vec* __fastcall Function(Vec* self, void*, const Vec* x);
#pragma comment(linker, "/alternatename:@Function@12=??4?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@QAEAAV01@ABV01@@Z")
static Vec g_new[5];
template<> template<> Inner* std::vector<Inner, std::allocator<Inner> >::_M_allocate_and_copy<const Inner*>(unsigned int n, const Inner* first, const Inner* last) { int count = last - first; CHECK(n == (unsigned int)count); Log("allocate"); for (int i = 0; i < count; ++i) { g_new[i].First = (char*)first[i].First; } return (Inner*)g_new; }
extern "C" void __fastcall Clear(Vec* self) { Log("clear"); }
static int g_assigned, g_constructed;
extern "C" Vec* __fastcall Assign(Vec* self, void*, const Vec* x) { ++g_assigned; self->First = x->First; return self; }
extern "C" Vec* __fastcall Construct(Vec* self, void*, const Vec* x) { ++g_constructed; self->First = x->First; return self; }
#pragma comment(linker, "/alternatename:?_M_clear@?$vector@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@V?$allocator@V?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@@2@@std@@IAEXXZ=@Clear@4")
#pragma comment(linker, "/alternatename:??4?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@QAEAAV01@ABV01@@Z=@Assign@12")
#pragma comment(linker, "/alternatename:??0?$vector@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@V?$allocator@VCModifierEntry@CTCHeroAttachableAppearanceModifiers@@@std@@@std@@QAE@ABV01@@Z=@Construct@12")
int main()
{
    for (int have = 0; have <= 4; ++have) for (int room = have; room <= 4; ++room) for (int n = 0; n <= 4; ++n) {
        Vec a[5], b[5]; int i; for (i = 0; i < 5; ++i) { a[i].First = (char*)(10 + i); b[i].First = (char*)(20 + i); } Vec v = { (char*)a, (char*)(a + have), (char*)(a + room) }, x = { (char*)b, (char*)(b + n), (char*)(b + 5) }; Fresh(); g_assigned = g_constructed = 0;
        Poison(); CHECK(Function(&v, 0, &x) == &v); EXPECT(n > room ? "allocate clear " : ""); CHECK(v.First == (n > room ? (char*)g_new : (char*)a) && v.Last == v.First + 12 * n && v.End == (n > room ? v.First + 12 * n : (char*)(a + room))); for (i = 0; i < n; ++i) CHECK(((Vec*)v.First)[i].First == (char*)(20 + i));
        int over = n > room ? 0 : have < n ? have : n; CHECK(g_assigned == over && g_constructed == (n > room ? 0 : n - over)); int gone = n <= room && have > n ? have - n : 0; CHECK(g_frees == gone); for (i = 0; i < gone; ++i) CHECK(g_freed[i] == (char*)(10 + n + i));
    }
    Vec v = { (char*)0x10, (char*)0x28, (char*)0x28 }; g_assigned = g_frees = 0; CHECK(Function(&v, 0, &v) == &v); EXPECT(""); CHECK(v.First == (char*)0x10 && v.Last == (char*)0x28 && g_assigned + g_frees == 0);
    printf(g_fails ? "00709660_TEST FAIL\n" : "00709660_TEST PASS\n");
    return g_fails ? 1 : 0;
}
