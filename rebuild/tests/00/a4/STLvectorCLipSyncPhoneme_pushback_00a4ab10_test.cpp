// Behaviour test of 0x00A4AB10, CArray<CLipSyncPhoneme>::push_back, run on the row's own object.
// Expected from the code of Fable.exe: with room the element is copied to the end; without room the block grows to twice the number (1 for an empty one), the elements are copied, the old ones
// destroyed and the old block is freed. The string of an element goes through its copy constructor. An element of the array itself may be given.
#include <cstdio>
#include <cstring>
#include <malloc.h>
struct Phoneme { long* Symbol; unsigned long Id; float Weight; };
struct Array { Phoneme* First; Phoneme* Last; Phoneme* End; };
static long g_symbols[3]; static int g_fails; static long g_wrong;
extern "C" void* __fastcall StubCopy(Phoneme* self, int, const Phoneme* other) { self->Symbol = other->Symbol; if (other->Symbol < g_symbols || other->Symbol >= g_symbols + 3) ++g_wrong; else ++*other->Symbol; return self; }
extern "C" void __fastcall StubDestroy(Phoneme* self) { if (self->Symbol < g_symbols || self->Symbol >= g_symbols + 3) ++g_wrong; else --*self->Symbol; self->Symbol = 0; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@StubCopy@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StubDestroy@4")
extern "C" void __fastcall Function(Array* self, int, const Phoneme* element);
#pragma comment(linker, "/alternatename:@Function@12=?push_back@?$CArray@VCLipSyncPhoneme@@@@QAEXABVCLipSyncPhoneme@@@Z")
int main()
{
    struct { unsigned long Front; Array A; unsigned long Back; } m = { 0x5A5A5A5A, { 0, 0, 0 }, 0x5A5A5A5A }; static const int room[9] = { 1, 2, 4, 4, 8, 8, 8, 8, 16 };
    for (int i = 0; i < 9; ++i) {
        Phoneme p = { &g_symbols[i % 3], 100 + i, i * 0.5f }; bool own = i == 2 || i == 5; if (own) p = m.A.First[0]; Phoneme* block = m.A.First; bool grows = m.A.Last == m.A.End;
        char* level = (char*)_alloca(16); Function(&m.A, 0, own ? &m.A.First[0] : &p); if (level - (char*)_alloca(16) != 16) ++g_fails;
        bool good = m.A.Last - m.A.First == i + 1 && m.A.End - m.A.First == room[i] && (grows || m.A.First == block) && m.Front == 0x5A5A5A5A && m.Back == 0x5A5A5A5A && _msize(m.A.First) == room[i] * sizeof(Phoneme);
        long held[3] = { 0, 0, 0 };
        for (int k = 0; k <= i; ++k) { int from = k == 2 || k == 5 ? 0 : k; if (m.A.First[k].Symbol != &g_symbols[from % 3] || m.A.First[k].Id != (unsigned long)(100 + from) || m.A.First[k].Weight != from * 0.5f) good = false; ++held[from % 3]; }
        for (int k = 0; k < 3; ++k) if (g_symbols[k] != held[k]) good = false;
        if (!good || g_wrong) { ++g_fails; printf("element %d: %d elements, room %d, strings %ld %ld %ld, wrong %ld\n", i, (int)(m.A.Last - m.A.First), (int)(m.A.End - m.A.First), g_symbols[0], g_symbols[1], g_symbols[2], g_wrong); }
    }
    printf(g_fails ? "00a4ab10_TEST FAIL\n" : "00a4ab10_TEST PASS\n"); return g_fails ? 1 : 0;
}
