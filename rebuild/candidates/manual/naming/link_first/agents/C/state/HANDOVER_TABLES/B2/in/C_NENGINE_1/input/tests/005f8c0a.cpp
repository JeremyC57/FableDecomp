// Behaviour test for 0x005F8C0A: std::__copy_ptrs over CDefPointer<const CHeroAbilityDef>
// Hands the range, the target, an iterator tag and a null distance to __copy and returns its answer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows

extern "C" void* __fastcall Function(void* first, void* last, void* result, void* tag);
#pragma comment(linker, "/alternatename:@Function@16=??$__copy_ptrs@PBV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PAV1@@std@@YIPAV?$CDefPointer@$$CBVCHeroAbilityDef@@@@PBV1@0PAV1@ABU__false_type@0@@Z")
static int g_calls;
class CHeroAbilityDef; template<class T> class CDefPointer; typedef CDefPointer<const CHeroAbilityDef> DefP;
namespace std { struct __false_type { }; struct random_access_iterator_tag { };
template<class I, class O> O __fastcall __uninitialized_copy(I, I, O, const __false_type&);
template<class I, class O, class D> O __fastcall __copy(I, I, O, const random_access_iterator_tag&, D*);
template<class I> void __fastcall __destroy_aux(I, I, const __false_type&); }
template<> DefP* __fastcall std::__copy(const DefP* first, const DefP* last, DefP* result, const std::random_access_iterator_tag& tag, int* distance) { ++g_calls; CHECK(first == (void*)1 && last == (void*)2 && result == (void*)3 && &tag != 0 && distance == 0); return (DefP*)4; }
int main()
{
    Poison(); CHECK(Function((void*)1, (void*)2, (void*)3, 0) == (void*)4); CHECK(g_calls == 1);
    printf(g_fails ? "005f8c0a_TEST FAIL\n" : "005f8c0a_TEST PASS\n");
    return g_fails ? 1 : 0;
}
