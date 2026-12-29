// Behaviour test for 0x00818C20: std::sort of the hit-location records
// An empty range does nothing; else the introsort loop with twice the binary logarithm as its depth, then the last insertion sort, in two parts above 16.
// The source of the row is compiled here: names of its unnamed namespace hold the path of the file, so no other object can bind them.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "00818c20.cpp"
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[2048]; static void Log(const char* what) { strcat(g_log, what); strcat(g_log, " "); }
#define EXPECT(s) do { if (strcmp(g_log, s)) { ++g_fails; printf("line %d: ran      %s\n   expected %s\n", __LINE__, g_log, s); } g_log[0] = 0; } while (0)
typedef THitLocationIntersectionElement E;
static E g_a[70]; static void Note(const char* what, const void* first, const void* last) { char b[60]; sprintf(b, "%s(%d,%d)", what, ((const char*)first - (const char*)g_a) / 32, ((const char*)last - (const char*)g_a) / 32); Log(b); }
namespace std {
template<class I, class T, class S, class C> void __fastcall __introsort_loop(I first, I last, T* type, S depth, C comp) { Note("loop", first, last); char b[20]; sprintf(b, "depth=%d", (int)depth); Log(b); CHECK(type == 0); }
template<class I, class C> void __fastcall __insertion_sort(I first, I last, C comp) { Note("sort", first, last); }
template<class I, class T, class C> void __fastcall __unguarded_insertion_sort_aux(I first, I last, T* type, C comp) { Note("rest", first, last); CHECK(type == 0); }
}
int main()
{
    static const int n[] = { 1, 2, 3, 4, 15, 16, 17, 63, 64 }, lg[] = { 0, 1, 1, 2, 3, 4, 4, 5, 6 }; std::sort(g_a, g_a, THitLocationIntersectionElementPred()); EXPECT("");
    for (int i = 0; i < 9; ++i) { char want[90]; std::sort(g_a, g_a + n[i], THitLocationIntersectionElementPred()); int c = sprintf(want, "loop(0,%d) depth=%d ", n[i], 2 * lg[i]); if (n[i] > 16) sprintf(want + c, "sort(0,16) rest(16,%d) ", n[i]); else sprintf(want + c, "sort(0,%d) ", n[i]); EXPECT(want); }
    printf(g_fails ? "00818c20_TEST FAIL\n" : "00818c20_TEST PASS\n");
    return g_fails ? 1 : 0;
}
