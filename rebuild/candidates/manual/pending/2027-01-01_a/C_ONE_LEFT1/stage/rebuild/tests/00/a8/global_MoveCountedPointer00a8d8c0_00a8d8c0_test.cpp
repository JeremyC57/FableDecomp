// Behaviour test for 0x00A8D8C0 __copy of CCountedPointer<CScopedMemoryHandle>: links the row's object. Each pointer of the range is assigned in turn: the old counter goes down and is ended at 0, the new one goes up; the same counter stays as it is.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#pragma comment(linker, "/alternatename:@Row@20=??$__copy@PAV?$CCountedPointer@VCScopedMemoryHandle@@@@PAV1@H@std@@YIPAV?$CCountedPointer@VCScopedMemoryHandle@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z")
#define WANT(x) do { if (!(x)) { if (++g_bad < 20) printf("line %d: %s\n", __LINE__, #x); } } while (0)
static int g_bad;
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
struct Counter { long count; void (__fastcall *end)(void*); void* data; }; struct Pointer { void* data; Counter* counter; };
static int g_ended, g_deleted; static const Counter* g_last; static Counter g_counters[8];
static void __fastcall End(void* data) { ++g_ended; WANT(data == g_counters + ((Counter*)data - g_counters)); g_last = (Counter*)data; }
void __cdecl operator delete(void* p) { ++g_deleted; WANT(p == g_last); }
extern "C" Pointer* __fastcall Row(Pointer* first, Pointer* last, Pointer* out, const void* tag, int*);
int main()
{
    for (int n = 0; n < 4; ++n) for (int mask = 0; mask < 1 << 4 * n; ++mask) {            // per place: source none, 0..2; target none, 0..2
        Pointer from[3], to[4]; long want[8]; int i, ended = 0; for (i = 0; i < 8; ++i) { g_counters[i].count = 0; g_counters[i].end = End; g_counters[i].data = g_counters + i; }
        for (i = 0; i < n; ++i) { int s = mask >> 4 * i & 3, t = mask >> (4 * i + 2) & 3; from[i].counter = s ? g_counters + s : 0; from[i].data = s ? (void*)(s * 16) : 0; to[i].counter = t ? g_counters + 3 + t : 0; if (t == 3) to[i].counter = from[i].counter; to[i].data = (void*)(t == 3 ? 77 : 99); if (from[i].counter) ++from[i].counter->count; if (to[i].counter) ++to[i].counter->count; }
        to[3].counter = (Counter*)5; to[3].data = (void*)6; for (i = 0; i < 8; ++i) want[i] = g_counters[i].count; void* kept[3];
        for (i = 0; i < n; ++i) { Counter *a = from[i].counter, *b = to[i].counter; kept[i] = a == b ? to[i].data : from[i].data; if (a != b) { if (b && --want[b - g_counters] == 0) ++ended; if (a) ++want[a - g_counters]; } }
        g_ended = g_deleted = 0; WANT(Row(from, from + n, to, 0, 0) == to + n); WANT(g_ended == ended && g_deleted == ended && to[3].counter == (Counter*)5 && to[3].data == (void*)6);
        for (i = 0; i < 8; ++i) WANT(g_counters[i].count == want[i]); for (i = 0; i < n; ++i) WANT(to[i].counter == from[i].counter && to[i].data == kept[i]);
    }
    printf(g_bad ? "00a8d8c0_TEST FAIL\n" : "00a8d8c0_TEST PASS\n");
    return g_bad ? 1 : 0;
}
