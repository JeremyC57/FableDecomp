// Behaviour test for 0x004E2AEC std::vector<CParticleAttachmentInfo>::_M_clear, linked with the row's object: the room is freed once; without room nothing is freed; elements and words stay.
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
struct E { long Words[4]; };                                            // 16 bytes, as NParticleAttachment::CParticleAttachmentInfo
static void Put(E& e, long tag) { for (int i = 0; i < 4; ++i) e.Words[i] = tag * 100 + i; }
static bool Holds(const E& e, long tag) { for (int i = 0; i < 4; ++i) if (e.Words[i] != tag * 100 + i) return false; return true; }
struct SVector { E* Start; E* Finish; E* End; };                        // the three words of STLport's vector
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
extern "C" void __fastcall Clear(SVector* self);
#pragma NAME("@Clear@4", "?_M_clear@?$vector@VCParticleAttachmentInfo@NParticleAttachment@@V?$allocator@VCParticleAttachmentInfo@NParticleAttachment@@@std@@@std@@IAEXXZ")

int main()
{
    static E a[4]; SVector v; for (int i = 0; i < 4; ++i) Put(a[i], 10 + i);
    v.Start = a; v.Finish = a + 3; v.End = a + 4; g_calls = 0; Clear(&v);
    CHECK(g_calls == 1 && IS(0, 'F', a, 0, 0) && v.Start == a && v.Finish == a + 3 && v.End == a + 4);
    for (int k = 0; k < 4; ++k) CHECK(Holds(a[k], 10 + k));
    g_calls = 0; v.Start = v.Finish = v.End = 0; Clear(&v); CHECK(g_calls == 0);
    puts("004e2aec_TEST PASS");
    return 0;
}
