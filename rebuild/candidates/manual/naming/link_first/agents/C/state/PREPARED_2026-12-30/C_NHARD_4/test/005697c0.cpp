// Behaviour test for 0x005697C0 std::vector<int>::resize, linked with the row's object: fewer elements: the end moves back; more: _M_fill_insert at the end with the count that is missing and the value by reference.
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <malloc.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
typedef int E;
struct SVector { E* Start; E* Finish; E* End; };                        // the three words of STLport's vector
extern "C" void __fastcall FillInsert(SVector* self, void*, int* place, unsigned int n, const int& value) { if (self) LOG('I', place, n, &value); }
#pragma NAME("?_M_fill_insert@?$vector@HV?$allocator@H@std@@@std@@QAEXPAHIABH@Z", "@FillInsert@20")
extern "C" void __fastcall Resize(SVector* self, void*, unsigned int n, const int& value);
#pragma NAME("@Resize@16", "?resize@?$vector@HV?$allocator@H@std@@@std@@QAEXIABH@Z")

int main()
{
    static int a[8]; int value = 77; SVector v;
    for (int n = 0; n <= 6; ++n) for (int to = 0; to <= 9; ++to) {
        g_case = n * 10 + to; g_calls = 0; int i; for (i = 0; i < 8; ++i) a[i] = 10 + i;
        v.Start = a; v.Finish = a + n; v.End = a + 7; Resize(&v, 0, to, value);
        if (to < n) CHECK(g_calls == 0 && v.Finish == a + to); else CHECK(g_calls == 1 && IS(0, 'I', a + n, to - n, &value) && v.Finish == a + n);
        CHECK(v.Start == a && v.End == a + 7); for (i = 0; i < 8; ++i) CHECK(a[i] == 10 + i);
    }
    puts("005697c0_TEST PASS");
    return 0;
}
