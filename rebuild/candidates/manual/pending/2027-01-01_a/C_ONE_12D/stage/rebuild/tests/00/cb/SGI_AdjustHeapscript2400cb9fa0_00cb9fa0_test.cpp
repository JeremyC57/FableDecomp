// Behaviour test for 0x00CB9FA0 std::__adjust_heap over the pairs of the persisted entities: links the row's object. The larger child moves up until the hole is at the bottom, then __push_heap takes the value there; keys are compared as 64-bit numbers without sign.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@SetText@12")
#pragma comment(linker, "/alternatename:@AdjustRow@40=??$__adjust_heap@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@HU12@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@HHU10@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
namespace std { template<class A, class B> struct pair; } namespace NScript { class CRuntimeScriptedEntityPersist { public: class CPersistInfo; }; } template<class K, class V> class CKeyPairCompareLess { public: unsigned char less; };
namespace std { template<> struct pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> { unsigned long words[6]; }; }
typedef std::pair<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TEntry; typedef CKeyPairCompareLess<unsigned __int64, NScript::CRuntimeScriptedEntityPersist::CPersistInfo> TCompare;
static int g_live;
struct Entry { unsigned long lo, hi; long a, b; long name; long pad; };
extern "C" {
long* __fastcall CopyText(long* s, int, const long* from) { *s = *from; ++g_live; return s; }
long* __fastcall SetText(long* s, int, const long* from) { *s = *from; return s; }
void __fastcall DropText(long* s) { *s = -1; --g_live; }
}
static Entry Make(unsigned long hi, unsigned long lo) { Entry e = { lo, hi, (long)(lo * 3), (long)(lo * 5), (long)(hi * 1000 + lo), 0 }; return e; }
static bool Whole(const Entry& e) { return e.a == (long)(e.lo * 3) && e.b == (long)(e.lo * 5) && e.name == (long)(e.hi * 1000 + e.lo); }
extern "C" void __fastcall AdjustRow(Entry* first, int hole, int len, Entry value, unsigned long less);
static Entry g_heap[8]; static int g_hole, g_top, g_pushed; static unsigned long g_lo, g_hi;
extern "C" void __fastcall Push(Entry* first, int hole, int top, Entry value, unsigned long less)
{
    WANT(first == g_heap && (less & 0xff) == 0x5a && Whole(value) && g_live == 2); g_hole = hole; g_top = top; g_lo = value.lo; g_hi = value.hi; ++g_pushed; DropText(&value.name);
}
namespace std { template<class I, class D, class T, class C> void __fastcall __push_heap(I first, D hole, D end, T value, C less);
template<> void __fastcall __push_heap(TEntry* first, int hole, int end, TEntry value, TCompare less) { Push((Entry*)first, hole, end, *(Entry*)&value, less.less); } }
static void Run(int hole, int len) { Entry v = Make(7, 7); g_live = 1; g_pushed = 0; AdjustRow(g_heap, hole, len, v, 0x5a); WANT(g_pushed == 1 && g_live == 0 && g_lo == 7 && g_hi == 7 && g_top == hole); }
static void Fill() { static const unsigned long k[8][2] = { { 9, 9 }, { 2, 1 }, { 1, 900 }, { 0, 5 }, { 0, 0xf0000000u }, { 1, 30 }, { 1, 30 }, { 0x80000000u, 1 } }; for (int i = 0; i < 8; ++i) g_heap[i] = Make(k[i][0], k[i][1]); }
static bool Is(int i, unsigned long hi, unsigned long lo) { return g_heap[i].hi == hi && g_heap[i].lo == lo && Whole(g_heap[i]); }
int main()
{
    Fill(); Run(0, 7); WANT(g_hole == 4 && Is(0, 2, 1) && Is(1, 0, 0xf0000000u) && Is(2, 1, 900) && Is(4, 0, 0xf0000000u));
    Fill(); Run(2, 7); WANT(g_hole == 6 && Is(2, 1, 30) && Is(0, 9, 9) && Is(1, 2, 1));                 // equal children: the right one
    Fill(); Run(2, 6); WANT(g_hole == 5 && Is(2, 1, 30));                                               // one child only
    Fill(); Run(1, 8); WANT(g_hole == 4 && Is(1, 0, 0xf0000000u) && Is(3, 0, 5));
    Fill(); Run(3, 8); WANT(g_hole == 7 && Is(3, 0x80000000u, 1));
    Fill(); Run(5, 8); WANT(g_hole == 5 && Is(5, 1, 30));
    printf(g_bad ? "00cb9fa0_TEST FAIL\n" : "00cb9fa0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
