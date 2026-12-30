// Behaviour test for 0x005F83D7: std::vector<CDefPointer<const CHeroAbilityDef> >::_M_allocate_and_copy
// A block for n pointers is allocated and the range is copied into it; without elements nothing is allocated.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows
static void* g_freed[64]; static int g_frees, g_mallocs; static unsigned int g_size;
static char g_heap[0x20000]; static unsigned int g_used;
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on) { ++g_mallocs; g_size = size; } char* p = g_heap + g_used; g_used += (size + 23) & ~7u; CHECK(g_used < sizeof g_heap); memset(p, 0x5B, size); return p; }      // never given out twice, filled with 5Bh
extern "C" void __cdecl free(void* p) { if (g_on && g_frees < 64) g_freed[g_frees++] = p; }
static void Fresh() { g_used = 0x4000; g_frees = g_mallocs = 0; g_size = 0; }
struct Vec { char* First; char* Last; char* End; };

extern "C" char* __fastcall Function(Vec* self, void*, unsigned int n, char* first, char* last);
#pragma comment(linker, "/alternatename:@Function@20=??$_M_allocate_and_copy@PBV?$CDefPointer@$$CBVCHeroAbilityDef@@@@@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@IPBV2@0@Z")
class CHeroAbilityDef; template<class T> class CDefPointer; typedef CDefPointer<const CHeroAbilityDef> DefP;
namespace std { struct __false_type { }; struct random_access_iterator_tag { };
template<class I, class O> O __fastcall __uninitialized_copy(I, I, O, const __false_type&);
template<class I, class O, class D> O __fastcall __copy(I, I, O, const random_access_iterator_tag&, D*);
template<class I> void __fastcall __destroy_aux(I, I, const __false_type&); }
static int g_copies; static void* g_target;
template<> DefP* __fastcall std::__uninitialized_copy(const DefP* first, const DefP* last, DefP* result, const std::__false_type& tag) { int size = (const char*)last - (const char*)first; ++g_copies; g_target = result; CHECK(&tag != 0); memcpy(result, first, size); return (DefP*)((char*)result + size); }
int main()
{
    static char source[] = "abcdefghijkl"; Vec v = { 0, 0, 0 };
    for (unsigned int n = 1; n < 6; ++n) { Fresh(); g_copies = 0; Poison(); char* p = Function(&v, 0, n, source, source + 4); CHECK(g_mallocs == 1 && g_size == 4 * n); CHECK(g_copies == 1 && g_target == p && !memcmp(p, "abcd", 4)); }
    Fresh(); g_copies = 0; Poison(); CHECK(Function(&v, 0, 0, source, source) == 0); CHECK(g_mallocs == 0 && g_copies == 1 && g_target == 0);
    printf(g_fails ? "005f83d7_TEST FAIL\n" : "005f83d7_TEST PASS\n");
    return g_fails ? 1 : 0;
}
