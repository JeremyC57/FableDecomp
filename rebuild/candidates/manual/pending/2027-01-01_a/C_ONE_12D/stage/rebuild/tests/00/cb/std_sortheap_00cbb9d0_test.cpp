// Behaviour test for 0x00CBB9D0 std::sort_heap over the pairs of the persisted entities: links the row's object. The largest pair goes behind the rest again and again until one is left; the whole pair moves, no string is lost.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyText@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@DropText@4")
#pragma comment(linker, "/alternatename:??4CCharString@@QAEABV0@ABV0@@Z=@SetText@12")
#pragma comment(linker, "/alternatename:@SortRow@12=??$sort_heap@PAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@std@@V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@std@@YIXPAU?$pair@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@0@0V?$CKeyPairCompareLess@_KVCPersistInfo@CRuntimeScriptedEntityPersist@NScript@@@@@Z")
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
extern "C" void __fastcall SortRow(Entry* first, Entry* last, unsigned long less);
static Entry g_heap[12]; static int g_len, g_calls;
static bool Below(const Entry& x, const Entry& y) { return x.hi < y.hi || (x.hi == y.hi && x.lo < y.lo); }
static void Sift(Entry* first, int hole, int len, const Entry& value)
{
    for (int child = 2 * hole + 1; child < len; child = 2 * hole + 1) { if (child + 1 < len && Below(first[child], first[child + 1])) ++child; if (!Below(value, first[child])) break; first[hole] = first[child]; hole = child; }
    first[hole] = value;
}
extern "C" void __fastcall Adjust(Entry* first, int hole, int len, Entry value, unsigned long less)
{
    WANT(first == g_heap && hole == 0 && len == --g_len && (less & 0xff) == 0x5a && Whole(value)); ++g_calls; Sift(first, hole, len, value); DropText(&value.name);
}
namespace std { template<class I, class D, class T, class C> void __fastcall __adjust_heap(I first, D hole, D end, T value, C less);
template<> void __fastcall __adjust_heap(TEntry* first, int hole, int end, TEntry value, TCompare less) { Adjust((Entry*)first, hole, end, *(Entry*)&value, less.less); } }
int main()
{
    for (int n = 0; n <= 12; ++n) {
        for (int i = 0; i < n; ++i) g_heap[i] = Make((i * 7) % 4, (i * 5 + 3) % 12);
        for (int k = n / 2 - 1; k >= 0; --k) { Entry v = g_heap[k]; Sift(g_heap, k, n, v); }
        g_len = n; g_calls = 0; g_live = 0; SortRow(g_heap, g_heap + n, 0x5a);
        WANT(g_live == 0 && g_calls == (n > 1 ? n - 1 : 0));
        for (int j = 0; j < n; ++j) WANT(Whole(g_heap[j]) && (j == 0 || !Below(g_heap[j], g_heap[j - 1])));
    }
    printf(g_bad ? "00cbb9d0_TEST FAIL\n" : "00cbb9d0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
