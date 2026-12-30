// Behaviour test for 0x00569F20 CPersistContext::TransferVector<int>, linked with the row's object: the name is checked first, then the mode decides: clear, the binary writer or reader on the save or load stream, or the two text functions with a wrapper that holds the vector.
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
static unsigned char g_context[0x40];                                     // Mode +0x18, load stream +0x24, save stream +0x28
struct SWrapper { void** Table; SVector* TransVector; };
extern "C" void __fastcall CheckCRC(void* self, void*, const char* name) { LOG('N', self, name, 0); }
extern "C" void __fastcall Clear(SVector* self) { LOG('C', self, 0, 0); }
extern "C" void __fastcall BinaryOut(void* stream, SVector* v) { LOG('O', stream, v, 0); }
extern "C" void __fastcall BinaryIn(void* stream, SVector* v) { LOG('I', stream, v, 0); }
extern "C" void Size() { } extern "C" void Resize() { } extern "C" void TransferOut() { } extern "C" void TransferIn() { }           // only their places in the table are asked for
static bool Table(void** t)
{
    void* f[4] = { (void*)Size, (void*)Resize, (void*)TransferOut, (void*)TransferIn }; for (int i = 0; i < 4; ++i) { bool in = false; for (int k = 0; k < 4; ++k) if (t[k] == f[i]) in = true; if (!in) return false; } return true;
}
extern "C" void __fastcall SaveText(void* self, void*, const char* name, SWrapper* w) { LOG('S', name, w->TransVector, self == g_context && Table(w->Table)); }
extern "C" void __fastcall LoadText(void* self, void*, const char* name, SWrapper* w) { LOG('L', name, w->TransVector, self == g_context && Table(w->Table)); }
#pragma NAME("?CheckCRC@CPersistContext@@IAEXPBD@Z", "@CheckCRC@12")
#pragma NAME("?clear@?$vector@HV?$allocator@H@std@@@std@@QAEXXZ", "@Clear@4")
#pragma NAME("??$GFSerialiseVectorBinaryOut@H@@YIXAAVCDataOutputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z", "@BinaryOut@8")
#pragma NAME("?GFSerialiseVectorBinaryOut@@YIXAAVCDataOutputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z", "@BinaryOut@8")
#pragma NAME("??$GFSerialiseVectorBinaryIn@H@@YIXAAVCMemoryDataInputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z", "@BinaryIn@8")
#pragma NAME("?GFSerialiseVectorBinaryIn@@YIXAAVCMemoryDataInputStream@@AAV?$vector@HV?$allocator@H@std@@@std@@@Z", "@BinaryIn@8")
#pragma NAME("?TransferVectorSaveText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableVectorGenericType@@@Z", "@SaveText@16")
#pragma NAME("?TransferVectorLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableVectorGenericType@@@Z", "@LoadText@16")
#pragma NAME("?Size@?$CPersistContext_TransferableVector@H@@EAEJXZ", "_Size")
#pragma NAME("?Resize@?$CPersistContext_TransferableVector@H@@EAEXJ@Z", "_Resize")
#pragma NAME("?TransferOut@?$CPersistContext_TransferableVector@H@@EAEXAAVCPersistContext@@AAVCCharString@@J@Z", "_TransferOut")
#pragma NAME("?TransferIn@?$CPersistContext_TransferableVector@H@@EAEXAAVCPersistContext@@AAVCStringParser@@J@Z", "_TransferIn")
extern "C" void __fastcall TransferVector(void* self, void*, const char* name, SVector* v);
#pragma NAME("@TransferVector@16", "??$TransferVector@H@CPersistContext@@QAEXPBDAAV?$vector@HV?$allocator@H@std@@@std@@@Z")

int main()
{
    SVector v = { 0, 0, 0 }; int save, load; const char* name = "Items"; static const int what[5] = { 'L', 'S', 'I', 'O', 'C' };
    for (int mode = 0; mode < 5; ++mode) {
        g_case = mode; g_calls = 0; memset(g_context, 0x5a, sizeof g_context); unsigned char before[0x40];
        *(long*)(g_context + 0x18) = mode; *(void**)(g_context + 0x24) = &load; *(void**)(g_context + 0x28) = &save; memcpy(before, g_context, 0x40);
        TransferVector(g_context, 0, name, &v);
        CHECK(g_calls == 2 && IS(0, 'N', g_context, name, 0));
        switch (what[mode]) {
        case 'C': CHECK(IS(1, 'C', &v, 0, 0)); break;
        case 'O': CHECK(IS(1, 'O', &save, &v, 0)); break;
        case 'I': CHECK(IS(1, 'I', &load, &v, 0)); break;
        case 'S': CHECK(IS(1, 'S', name, &v, 1)); break;                // 1: the class table of the wrapper holds the four functions
        case 'L': CHECK(IS(1, 'L', name, &v, 1)); break;
        }
        CHECK(memcmp(before, g_context, 0x40) == 0 && v.Start == 0 && v.Finish == 0 && v.End == 0);
    }
    puts("00569f20_TEST PASS");
    return 0;
}
