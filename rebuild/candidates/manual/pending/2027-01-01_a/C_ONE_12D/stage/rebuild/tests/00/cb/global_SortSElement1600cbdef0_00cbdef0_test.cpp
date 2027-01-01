// Behaviour test for 0x00CBDEF0 std::sort over the pairs of the entity scripts: links the row's object. Introsort with twice the rounded-down logarithm as depth, then insertion over the first 16 pairs and the unguarded pass over the rest.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#pragma comment(linker, "/alternatename:@SortRow@12=??$sort@PAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@std@@V?$CKeyPairCompareLess@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@@@std@@YIXPAU?$pair@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@0@0V?$CKeyPairCompareLess@_KV?$CCountedPointer@VCActiveEntityScriptBase@@@@@@@Z")
#define WANT(x) do { if (!(x)) { ++g_bad; printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> class CCountedPointer;
namespace std { template<class A, class B> struct pair; }
class CActiveEntityScriptBase; template<class K, class V> class CKeyPairCompareLess { public: unsigned char less; };
typedef std::pair<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TEntry; typedef CKeyPairCompareLess<unsigned __int64, CCountedPointer<CActiveEntityScriptBase> > TCompare;
struct Pair { unsigned __int64 key; void* data; long* info; };
extern "C" void __fastcall SortRow(Pair* first, Pair* last, unsigned long less);
static Pair g_pairs[128]; static char g_log[200];
static int At(Pair* p) { return (int)(p - g_pairs); }
extern "C" {
void __fastcall Intro(Pair* a, Pair* b, Pair* none, long depth, unsigned long less) { WANT(none == 0 && (less & 0xff) == 0x5a); sprintf(g_log + strlen(g_log), "intro %d %d %ld;", At(a), At(b), depth); }
void __fastcall Insertion(Pair* a, Pair* b, unsigned long less) { WANT((less & 0xff) == 0x5a); sprintf(g_log + strlen(g_log), "ins %d %d;", At(a), At(b)); }
void __fastcall Unguarded(Pair* a, Pair* b, Pair* none, unsigned long less) { WANT(none == 0 && (less & 0xff) == 0x5a); sprintf(g_log + strlen(g_log), "rest %d %d;", At(a), At(b)); }
}
namespace std {
template<class I, class T, class D, class C> void __fastcall __introsort_loop(I, I, T*, D, C); template<class I, class C> void __fastcall __insertion_sort(I, I, C); template<class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I, I, T*, C);
template<> void __fastcall __introsort_loop(TEntry* a, TEntry* b, TEntry* none, int depth, TCompare less) { Intro((Pair*)a, (Pair*)b, (Pair*)none, depth, less.less); }
template<> void __fastcall __insertion_sort(TEntry* a, TEntry* b, TCompare less) { Insertion((Pair*)a, (Pair*)b, less.less); }
template<> void __fastcall __unguarded_insertion_sort_aux(TEntry* a, TEntry* b, TEntry* none, TCompare less) { Unguarded((Pair*)a, (Pair*)b, (Pair*)none, less.less); }
}
static const char* Run(int a, int b) { g_log[0] = 0; SortRow(g_pairs + a, g_pairs + b, 0x5a); return g_log; }
int main()
{
    WANT(strcmp(Run(3, 3), "") == 0);
    WANT(strcmp(Run(0, 1), "intro 0 1 0;ins 0 1;") == 0);
    WANT(strcmp(Run(2, 5), "intro 2 5 2;ins 2 5;") == 0);
    WANT(strcmp(Run(0, 16), "intro 0 16 8;ins 0 16;") == 0);
    WANT(strcmp(Run(1, 18), "intro 1 18 8;ins 1 17;rest 17 18;") == 0);
    WANT(strcmp(Run(0, 127), "intro 0 127 12;ins 0 16;rest 16 127;") == 0);
    printf(g_bad ? "00cbdef0_TEST FAIL\n" : "00cbdef0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
