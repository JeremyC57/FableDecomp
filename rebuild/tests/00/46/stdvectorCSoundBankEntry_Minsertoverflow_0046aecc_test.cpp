// Behaviour test for 0x0046AECC vector<CSoundBankEntry>::_M_insert_overflow(pos, x, tag, n, at_end): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:@row@28=?_M_insert_overflow@?$vector@VCSoundBankEntry@@V?$allocator@VCSoundBankEntry@@@std@@@std@@IAEXPAVCSoundBankEntry@@ABV3@ABU__false_type@2@I_N@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <malloc.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
static void* g_freed[64]; static int g_frees;
extern "C" void __cdecl free(void* p) { if (g_frees < 64) g_freed[g_frees] = p; ++g_frees; }   // the program's only free: it records and keeps the block
static int Freed(const void* p) { int n = 0; for (int i = 0; i < g_frees && i < 64; ++i) if (g_freed[i] == p) ++n; return n; }
struct E { long w[5]; }; struct Vec { E* first; E* last; E* end; };
static E Make(long k) { E e; for (int i = 0; i < 5; ++i) e.w[i] = k * 1000 + i; return e; }
static bool Same(const E& a, const E& b) { return memcmp(&a, &b, sizeof a) == 0; }
static E g_old[8]; static void Reset(Vec*) { g_frees = 0; }
extern "C" void __fastcall row(Vec* t, void*, E* pos, const E* x, const void* tag, unsigned n, unsigned char at_end);

int main()
{
    for (int size = 0; size <= 4; ++size) for (int spare = 0; spare < 2; ++spare) for (int pos = 0; pos <= size; ++pos) for (unsigned n = 0; n <= 5; ++n) for (int at_end = 0; at_end < 2; ++at_end) {
        ++g_case; bool none = size == 0 && spare == 0; for (int j = 0; j < 8; ++j) g_old[j] = Make(j + 1); const E x = Make(50);
        Vec v = { none ? 0 : g_old, none ? 0 : g_old + size, none ? 0 : g_old + size + spare }; Reset(&v);
        row(&v, 0, v.first + pos, &x, "", n, (unsigned char)at_end);
        unsigned len = size + (n > (unsigned)size ? n : size), used = pos + n + (at_end ? 0 : size - pos);
        CHECK(len ? v.first && v.first != g_old && _msize(v.first) == len * sizeof(E) : v.first == 0);
        CHECK(v.end == v.first + len && v.last == v.first + used && g_frees == !none && (none || g_freed[0] == g_old));
        if (used > len) return 1;
        for (unsigned i = 0; i < used; ++i) CHECK(Same(v.first[i], i < (unsigned)pos ? Make(i + 1) : i < pos + n ? x : Make(i - n + 1)));
        for (int o = 0; o < 8; ++o) CHECK(Same(g_old[o], Make(o + 1)));
        
    }
    puts("0046aecc_TEST PASS");
    return 0;
}
