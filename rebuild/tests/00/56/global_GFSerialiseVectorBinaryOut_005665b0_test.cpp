// Behaviour test for 0x005665B0 GFSerialiseVectorBinaryOut<int>, linked with the row's object: the count, then every element with WriteSLONG on the same stream.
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
extern "C" void __fastcall WriteSLONG(void* self, void*, long value) { LOG('W', self, value, 0); }
#pragma NAME("?WriteSLONG@CDataOutputStream@@QAEXJ@Z", "@WriteSLONG@12")
extern "C" void __fastcall SerialiseOut(void* stream, SVector* v);
#pragma NAME("@SerialiseOut@8", "??$GFSerialiseVectorBinaryOut@H@@YIXAAVCDataOutputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z")

int main()
{
    static int a[8]; int stream; SVector v; for (int k = 0; k < 8; ++k) a[k] = 500 + k * 7;
    for (int n = 0; n <= 7; ++n) {
        g_case = n; g_calls = 0; v.Start = a; v.Finish = a + n; v.End = a + 8;
        SerialiseOut(&stream, &v);
        CHECK(g_calls == n + 1 && IS(0, 'W', &stream, n, 0)); for (int i = 0; i < n; ++i) CHECK(IS(i + 1, 'W', &stream, 500 + i * 7, 0));
    }
    puts("005665b0_TEST PASS");
    return 0;
}
