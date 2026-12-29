// Behaviour test for 0x00870480 CSmallVector<CThingComponentSet::CEntry, 8>::push_back(const CEntry&), linked with the row's object (the test only declares the
// function): the vector grows by one entry (resize with a default entry, a stand-in here), then the last entry becomes a copy of the given one.
#include <stdio.h>
#include <string.h>
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s\n", __LINE__, #c); return 1; } } while (0)
class CThingComponentSet { public: class CEntry { public: unsigned char Data[9]; }; };
typedef CThingComponentSet::CEntry CEntry;
template <class T, long N> class CSmallVector { public: T* Start; signed char Size; unsigned char Pad[3]; void resize(long n, const T& fill); void push_back(const T& entry); };
typedef CSmallVector<CEntry, 8> Vector;
static CEntry g_array[2][128]; static int g_which = 0, g_resizes = 0, g_defaults = 0; static Vector g_vector;
template <> void CSmallVector<CEntry, 8>::resize(long n, const CEntry& fill)                                     // 0x00870370; the array moves every time
{
    static const unsigned char empty[9] = { 0xFF, 0xFF, 0xFF, 0xFF, 0, 0, 0, 0, 0 };
    ++g_resizes; g_defaults += this == &g_vector && n == Size + 1 && memcmp(fill.Data, empty, 9) == 0;
    CEntry* to = g_array[g_which ^= 1]; memset(to, 0x5A, sizeof(g_array[0])); for (int i = 0; i < Size; ++i) to[i] = Start[i]; to[n - 1] = fill; Start = to; Size = (signed char)n;
}
static CEntry Entry(int v) { CEntry e; for (int i = 0; i < 9; ++i) e.Data[i] = (unsigned char)(v * 9 + i + 1); return e; }
int main()
{
    int i, n; CHECK(sizeof(CEntry) == 9 && sizeof(Vector) == 8); g_vector.Start = 0; g_vector.Size = 0; memset(g_vector.Pad, 0x5A, 3);
    for (n = 1; n <= 100; ++n) {
        CEntry e = Entry(n); g_vector.push_back(e); CEntry same = Entry(n);
        CHECK(g_vector.Size == n && g_resizes == n && g_defaults == n && g_vector.Start == g_array[g_which] && memcmp(&e, &same, 9) == 0);
        CHECK(g_vector.Pad[0] == 0x5A && g_vector.Pad[1] == 0x5A && g_vector.Pad[2] == 0x5A);
        for (i = 0; i < n; ++i) { CEntry want = Entry(i + 1); CHECK(memcmp(&g_vector.Start[i], &want, 9) == 0); }
        CHECK(g_vector.Start[n].Data[0] == 0x5A);
    }
    printf("00870480_TEST PASS\n");
    return 0;
}
