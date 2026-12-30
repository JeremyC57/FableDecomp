// Behaviour test for 0x00566330 CPersistContext_TransferableVector<int>::TransferIn, linked with the row's object: CPersistTraitsSLONG reads one long, it goes into the element of that index.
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
static long g_value;
extern "C" void __fastcall TraitsIn(void* context, void* parser, long& value) { LOG('T', context, parser, 0); value = g_value; }
#pragma NAME("?TransferIn@CPersistTraitsSLONG@@SIXAAVCPersistContext@@AAVCStringParser@@AAJ@Z", "@TraitsIn@12")
extern "C" void __fastcall TransferIn(void* self, void*, void* context, void* parser, long index);
#pragma NAME("@TransferIn@20", "?TransferIn@?$CPersistContext_TransferableVector@H@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z")

int main()
{
    static int a[8]; int context, parser; SVector v = { a, a + 8, a + 8 }; struct { void* Table; SVector* TransVector; } self = { 0, &v };
    for (int n = 0; n < 8; ++n) {
        g_case = n; g_calls = 0; int i; for (i = 0; i < 8; ++i) a[i] = 10 + i;
        g_value = -300 - n; TransferIn(&self, 0, &context, &parser, n);
        CHECK(g_calls == 1 && IS(0, 'T', &context, &parser, 0) && v.Start == a && v.Finish == a + 8 && self.TransVector == &v);
        for (i = 0; i < 8; ++i) CHECK(a[i] == (i == n ? -300 - n : 10 + i));
    }
    puts("00566330_TEST PASS");
    return 0;
}
