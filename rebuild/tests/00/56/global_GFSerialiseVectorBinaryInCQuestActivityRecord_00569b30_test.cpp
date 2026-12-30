// Behaviour test for 0x00569B30 GFSerialiseVectorBinaryIn<int>, linked with the row's object: the count, resize to it with 0, then every element from the stream; what is not in the read chunk comes from ReadWithSrcChunkOverflow.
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
struct SStream { long Before; long Position; long Middle; char* Chunk; long Middle2; long Left; long Source; };       // Position +0x04, place in the chunk +0x0c, bytes left +0x14
static long* g_from;                                                    // the whole of the stream
extern "C" void __fastcall ReadOverflow(SStream* self, void*, void* to, long size) { LOG('O', self, size, 0); memcpy(to, (char*)g_from + (self->Position - 100), size); self->Position += size; }
#pragma NAME("?ReadWithSrcChunkOverflow@CDataInputStream@@AAEXPAEJ@Z", "@ReadOverflow@16")
extern "C" void __fastcall Resize(SVector* self, void*, unsigned int n, const int& value) { LOG('Z', self, n, value); self->Finish = self->Start + n; }
#pragma NAME("?resize@?$vector@HV?$allocator@H@std@@@std@@QAEXIABH@Z", "@Resize@16")
extern "C" void __fastcall SerialiseIn(SStream* stream, SVector* v);
#pragma NAME("@SerialiseIn@8", "??$GFSerialiseVectorBinaryIn@H@@YIXAAVCMemoryDataInputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z")

int main()
{
    static long data[12]; static int room[16]; SStream s; SVector v;
    for (int n = 0; n <= 6; ++n) for (int part = 0; part <= n + 1; ++part) {        // `part` values stand in the chunk, the others come one by one
        g_case = n * 10 + part; g_calls = 0; int i;
        data[0] = n; for (i = 0; i < 11; ++i) data[1 + i] = 500 + i;
        for (i = 0; i < 16; ++i) room[i] = 9;
        memset(&s, 0x5a, sizeof s); s.Position = 100; s.Chunk = (char*)data; s.Left = part * 4; g_from = data;
        v.Start = v.Finish = room; v.End = room + 16;
        SerialiseIn(&s, &v);
        CHECK(g_calls == 1 + (n + 1 - part) && v.Start == room && v.Finish == room + n);
        CHECK(IS(part ? 0 : 1, 'Z', &v, n, 0));                         // resized once, right behind the count, with 0
        for (i = 0; i < n; ++i) CHECK(room[i] == 500 + i);
        for (; i < 16; ++i) CHECK(room[i] == 9);
        CHECK(s.Position == 100 + (n + 1) * 4 && s.Chunk == (char*)(data + part) && s.Left == 0 && s.Before == 0x5a5a5a5a && s.Middle == 0x5a5a5a5a && s.Source == 0x5a5a5a5a);
    }
    puts("00569b30_TEST PASS");
    return 0;
}
