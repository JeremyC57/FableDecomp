// Behaviour test for 0x0065F943: std::find_if over the torch tasks with CIsThingInvolvedWithTask
// Hands both iterators, the predicate and an iterator tag to __find_if and returns its answer.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static int g_sink, g_on; static void Poison() { unsigned char b[1200]; g_on = 1; memset(b, 0x5B, sizeof b); g_sink += b[g_fails & 1023]; }                                  // so that a lost start value on the stack shows

extern "C" void** __fastcall Function(void** result, void* unused, void* first, void* last, void* pred);
#pragma comment(linker, "/alternatename:@Function@20=??$find_if@U?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@std@@VCIsThingInvolvedWithTask@@@std@@YI?AU?$_List_iterator@V?$CCountedPointer@VCVillageTaskTorch@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCVillageTaskTorch@@@@@std@@@0@U10@0VCIsThingInvolvedWithTask@@@Z")
static int g_calls;
class CVillageTaskTorch; class CIsThingInvolvedWithTask { public: void* Thing; }; template<class T> class CCountedPointer;
namespace std { template<class T> struct _Nonconst_traits; template<class T, class R> struct _List_iterator { void* At; _List_iterator(void* p) : At(p) { } _List_iterator(const _List_iterator& o) : At(o.At) { } };
struct input_iterator_tag; template<class I, class P> I __fastcall __find_if(I first, I last, P pred, const input_iterator_tag& tag); template<class I, class P> I __fastcall find_if(I first, I last, P pred); }
typedef std::_List_iterator<CCountedPointer<CVillageTaskTorch>, std::_Nonconst_traits<CCountedPointer<CVillageTaskTorch> > > Iter;
namespace std { template<> Iter __fastcall __find_if(Iter first, Iter last, CIsThingInvolvedWithTask pred, const input_iterator_tag& tag) { ++g_calls; CHECK(first.At == (void*)0x101 && last.At == (void*)0x202 && pred.Thing == (void*)0x303 && &tag != 0); return Iter((void*)0x404); } }
int main()
{
    void* found = 0; Poison(); CHECK(Function(&found, 0, (void*)0x101, (void*)0x202, (void*)0x303) == &found); CHECK(found == (void*)0x404 && g_calls == 1);
    printf(g_fails ? "0065f943_TEST FAIL\n" : "0065f943_TEST PASS\n");
    return g_fails ? 1 : 0;
}
