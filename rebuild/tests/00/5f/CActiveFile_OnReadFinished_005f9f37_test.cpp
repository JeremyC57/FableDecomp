// Behaviour test for 0x005F9F37: std::vector<CDefPointer<const CHeroAbilityDef> >::_M_clear()
// The elements are destroyed first, then the block is freed; an empty vector without a block frees nothing.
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

extern "C" void __fastcall Function(Vec* self);
#pragma comment(linker, "/alternatename:@Function@4=?_M_clear@?$vector@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@V?$allocator@V?$CDefPointer@$$CBVCHeroAbilityDef@@@@@std@@@std@@IAEXXZ")
class CHeroAbilityDef; template<class T> class CDefPointer; typedef CDefPointer<const CHeroAbilityDef> DefP;
namespace std { struct __false_type { }; struct random_access_iterator_tag { };
template<class I, class O> O __fastcall __uninitialized_copy(I, I, O, const __false_type&);
template<class I, class O, class D> O __fastcall __copy(I, I, O, const random_access_iterator_tag&, D*);
template<class I> void __fastcall __destroy_aux(I, I, const __false_type&); }
static char* g_from; static char* g_to; static int g_destroyed;
template<> void __fastcall std::__destroy_aux(DefP* first, DefP* last, const std::__false_type& tag) { ++g_destroyed; g_from = (char*)first; g_to = (char*)last; CHECK(&tag != 0); CHECK(g_frees == 0); }
int main()
{
    static char block[40]; Vec v = { block, block + 12, block + 40 }; Fresh(); Poison(); Function(&v); CHECK(g_destroyed == 1 && g_from == block && g_to == block + 12); CHECK(g_frees == 1 && g_freed[0] == block);
    Vec e = { 0, 0, 0 }; Fresh(); Poison(); Function(&e); CHECK(g_destroyed == 2 && g_from == 0 && g_to == 0 && g_frees == 0);
    printf(g_fails ? "005f9f37_TEST FAIL\n" : "AUTO_TINY_005f9f37_TEST PASS\n");
    return g_fails ? 1 : 0;
}
