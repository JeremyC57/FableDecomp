// Behaviour test for 0x0046C022 vector<CReverbEnvironmentEntry>::_M_fill_insert(pos, n, x): links the row's object; the row and its callees are bound by their linker names.
#pragma comment(linker, "/alternatename:?_M_insert_overflow@?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@IAEXPAVCReverbEnvironmentEntry@@ABV3@ABU__false_type@2@I_N@Z=@overflow@28")
#pragma comment(linker, "/alternatename:@row@20=?_M_fill_insert@?$vector@VCReverbEnvironmentEntry@@V?$allocator@VCReverbEnvironmentEntry@@@std@@@std@@QAEXPAVCReverbEnvironmentEntry@@IABV3@@Z")
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define CHECK(x) if (!(x)) { printf("FAIL case %d line %d\n", g_case, __LINE__); return 1; }
static int g_case;
class CReverbEnvironmentEntry { public: long w[21]; };
typedef CReverbEnvironmentEntry E; struct Vec { E* first; E* last; E* end; };
static E Make(long k) { E e; for (int i = 0; i < 21; ++i) e.w[i] = k * 1000 + i; return e; }
static bool Same(const E& a, const E& b) { return memcmp(&a, &b, sizeof a) == 0; }
static int g_fills, g_over, g_bad; static E* g_at; static unsigned g_count; static Vec* g_vec; static E* g_pos; static const E* g_x; static unsigned g_n;
namespace std { template<class F, class N, class T> F __fastcall uninitialized_fill_n(F at, N n, const T& x) { ++g_fills; g_at = at; g_count = n; for (; n; --n, ++at) *at = x; return at; }
template E* __fastcall uninitialized_fill_n<E*, unsigned, E>(E*, unsigned, const E&); }
extern "C" void __fastcall overflow(Vec* t, void*, E* pos, const E* x, const void* tag, unsigned n, unsigned char at_end) { ++g_over; if (t != g_vec || pos != g_pos || x != g_x || !tag || n != g_n || at_end != 0) ++g_bad; }
extern "C" void __fastcall row(Vec* t, void*, E* pos, unsigned n, const E* x);

int main()
{
    static E buf[12]; static E want[12]; const E none = Make(-7);
    for (int size = 0; size <= 5; ++size) for (int cap = size; cap <= 10; ++cap) for (int pos = 0; pos <= size; ++pos) for (unsigned n = 0; n <= 5; ++n) for (int alias = -1; alias < size; ++alias) {
        ++g_case; for (int i = 0; i < 12; ++i) buf[i] = want[i] = none; for (int j = 0; j < size; ++j) buf[j] = want[j] = Make(j + 1);
        E apart = Make(50); const E value = alias < 0 ? apart : buf[alias]; const E* x = alias < 0 ? &apart : &buf[alias];   // x may be an element of the vector itself
        Vec v = { buf, buf + size, buf + cap }; g_vec = &v; g_pos = buf + pos; g_x = x; g_n = n; g_fills = g_over = g_bad = 0;
        row(&v, 0, buf + pos, n, x);
        bool room = (unsigned)(cap - size) >= n, moved = n && room;
        CHECK(g_bad == 0 && g_over == (n && !room) && v.first == buf && v.end == buf + cap && v.last == buf + size + (moved ? n : 0));
        if (moved) { for (int k = size - 1; k >= pos; --k) want[k + n] = want[k]; for (unsigned m = 0; m < n; ++m) want[pos + m] = value; }
        for (int q = 0; q < 12; ++q) CHECK(Same(buf[q], want[q]));
        int after = size - pos; CHECK(g_fills == (moved && n >= (unsigned)after)); if (g_fills) CHECK(g_at == buf + size && g_count == n - after);
    }
    puts("0046c022_TEST PASS");
    return 0;
}
