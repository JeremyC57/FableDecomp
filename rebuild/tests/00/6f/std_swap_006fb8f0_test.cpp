// Behaviour test of 0x006FB8F0, std::swap of two entries of the map of extra events, run on the row's own object.
// Expected from the code of Fable.exe: keys and events change places, each entry gets a block of its own, every block that is no longer used goes back once, and an entry without
// events gets an empty block. The same entry given twice stays as it is: the assignment compares the addresses first.
#include <malloc.h>
#include <stdio.h>
#include <string.h>
struct Event { unsigned long Bits; float Time; };
struct Entry { unsigned long Key; Event* Start; int Size; };
static char g_pool[32][64]; static int g_used, g_live, g_bad; static int g_state[32];
static void* Take(unsigned int n) { if (g_used == 32 || n > 64) { ++g_bad; return g_pool[31]; } memset(g_pool[g_used], 0x77, 64); g_state[g_used] = 1; ++g_live; return g_pool[g_used++]; }
void* __cdecl operator new[](unsigned int n) { return Take(n); }
void __cdecl operator delete[](void* p)
{
    if (!p) return;
    int i = (int)((char*)p - g_pool[0]) / 64; if (i < 0 || i >= g_used || g_state[i] != 1) { ++g_bad; return; }
    g_state[i] = 2; --g_live; memset(p, 0xDD, 64);   // what is read after the release is not the old text
}
extern "C" void __fastcall Function(Entry* a, Entry* b);
#pragma comment(linker, "/alternatename:@Function@8=??$swap@U?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@std@@@std@@YIXAAU?$pair@KV?$CSmallVector@VCEvent@NAnimationEvents@@$0CA@@@@0@0@Z")
static int g_fails;
static void Fill(Entry& e, unsigned long key, int n, unsigned long first)
{
    e.Key = key; e.Size = n; e.Start = n < 0 ? 0 : (Event*)Take(8 * n + 1); if (n < 0) e.Size = 0;
    for (int i = 0; i < n; ++i) { e.Start[i].Bits = first + i; e.Start[i].Time = (float)((first & 0xFFF) + i) * 0.5f; }
}
static void Check(const char* what, const Entry& e, unsigned long key, int n, unsigned long first)
{
    bool ok = e.Key == key && e.Size == n && e.Start != 0;
    for (int i = 0; ok && i < n; ++i) ok = e.Start[i].Bits == first + i && e.Start[i].Time == (float)((first & 0xFFF) + i) * 0.5f;
    if (!ok) { ++g_fails; printf("%s: key %lu, size %d\n", what, e.Key, e.Size); }
}
static int Registers(Entry* a, Entry* b)   // the call keeps the stack level
{
    char* level = (char*)_alloca(16); Function(a, b); return level - (char*)_alloca(16) == 16;
}
int main()
{
    static const int sizes[5][2] = {{2, 1}, {1, 3}, {0, 2}, {4, 4}, {-1, 1}};
    for (int run = 0; run < 5; ++run) {
        struct { unsigned long Front; Entry A, B; unsigned long Back; } m; m.Front = m.Back = 0x5B5B5B5B; g_used = g_live = g_bad = 0; memset(g_state, 0, sizeof g_state);
        int n = sizes[run][0], k = sizes[run][1]; Fill(m.A, 0xC0000011, n, 0x80000100); Fill(m.B, 0x22, k, 0x40000200);
        if (!Registers(&m.A, &m.B)) { ++g_fails; printf("run %d: the stack moved\n", run); }
        Check("a", m.A, 0x22, k, 0x40000200); Check("b", m.B, 0xC0000011, n < 0 ? 0 : n, 0x80000100);
        if (g_live != 2 || g_bad || m.A.Start == m.B.Start || m.Front != 0x5B5B5B5B || m.Back != 0x5B5B5B5B) { ++g_fails; printf("run %d: %d blocks live, %d wrong\n", run, g_live, g_bad); }
    }
    Entry one; g_used = g_live = g_bad = 0; memset(g_state, 0, sizeof g_state); Fill(one, 0x33, 3, 0x40000300); Event* block = one.Start;
    Function(&one, &one); Check("one entry twice", one, 0x33, 3, 0x40000300); if (g_live != 1 || g_bad || g_used != 3 || one.Start == block) { ++g_fails; printf("one entry twice: %d blocks live, %d wrong, %d taken\n", g_live, g_bad, g_used); }
    printf(g_fails ? "FAIL\n" : "006fb8f0_TEST PASS\n"); return g_fails ? 1 : 0;
}
