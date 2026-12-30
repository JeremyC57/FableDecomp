// Behaviour test for 0x00567AC0 std::vector<int>::clear, linked with the row's object: the end goes back to the start; room and elements stay.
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
extern "C" void __fastcall Clear(SVector* self);
#pragma NAME("@Clear@4", "?clear@?$vector@HV?$allocator@H@std@@@std@@QAEXXZ")

int main()
{
    static int a[6] = { 1, 2, 3, 4, 5, 6 }; SVector v;
    for (int n = 0; n <= 5; ++n) {
        g_case = n; v.Start = a; v.Finish = a + n; v.End = a + 6; Clear(&v);
        CHECK(v.Start == a && v.Finish == a && v.End == a + 6); for (int i = 0; i < 6; ++i) CHECK(a[i] == i + 1);
    }
    v.Start = v.Finish = v.End = 0; Clear(&v); CHECK(v.Start == 0 && v.Finish == 0 && v.End == 0);
    puts("00567ac0_TEST PASS");
    return 0;
}
