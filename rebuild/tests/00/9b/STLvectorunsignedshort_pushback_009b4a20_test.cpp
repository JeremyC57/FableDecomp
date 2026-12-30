// Behaviour test of 0x009B4A20, run on the object of the row: numbers are appended one by one, the array grows when it is full and keeps what it holds; a number of the array itself can be appended
#define ROW "009b4a20"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
static int g_bad, g_live;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
// The calls are written down with Did and read back in their order with WAS; END says that none is left.
struct SCall { char What; long A[4]; }; static SCall g_calls[256]; static int g_did, g_read;
static void Did(char what, long a = 0, long b = 0, long c = 0, long d = 0) { SCall x; x.What = what; x.A[0] = a; x.A[1] = b; x.A[2] = c; x.A[3] = d; if (g_did < 256) g_calls[g_did++] = x; }
static void Was(int line, char what, long a = 0, long b = 0, long c = 0, long d = 0)
{
    SCall x = { 0 }; if (g_read < g_did) x = g_calls[g_read]; ++g_read;
    if (x.What != what || x.A[0] != a || x.A[1] != b || x.A[2] != c || x.A[3] != d) { ++g_bad; printf("%s line %d: call %c %lx %lx %lx %lx, not %c %lx %lx %lx %lx\n", ROW, line, x.What ? x.What : '-', x.A[0], x.A[1], x.A[2], x.A[3], what, a, b, c, d); }
}
#define END do { CHECK(g_read == g_did); g_read = g_did = 0; } while (0)
#define WAS Was(__LINE__,
static long& W(void* p, unsigned offset) { return *(long*)((char*)p + offset); }
static float& F(void* p, unsigned offset) { return *(float*)((char*)p + offset); }
// Dirty fills the stack, and heap blocks that it gives back again, with 0x5A before each call of the row's function, so that a start value which is lost shows.
static int g_fill = 0x5A;
static void FillHeap() { static void* p[24][16]; for (int i = 0; i < 24; ++i) for (int k = 0; k < 16; ++k) memset(p[i][k] = malloc(4 * i + 4), 0x5A, 4 * i + 4); for (int n = 0; n < 24 * 16; ++n) free(p[0][n]); }
static void FillRoom() { char room[0x1800]; memset(room, g_fill, sizeof room); FillHeap(); } static void (*Dirty)() = FillRoom;
inline void* __cdecl operator new(unsigned int, void* where) { return where; }
int __cdecl main();
template <class T> class CArray { public: void push_back(const T& value); T* First; T* Last; T* End; };
int main()
{
    CArray<unsigned short> list = { 0, 0, 0 }; unsigned short after = 0x1234;
    for (int i = 0; i < 40; ++i) { unsigned short x = (unsigned short)(1000 * i + 7); unsigned short* old = list.First; bool full = list.Last == list.End; (Dirty(), list).push_back(x); CHECK(list.Last - list.First == i + 1 && list.End >= list.Last && x == (unsigned short)(1000 * i + 7) && (full || list.First == old)); for (int k = 0; k <= i; ++k) CHECK(list.First[k] == (unsigned short)(1000 * k + 7)); }
    while (list.Last != list.End) list.push_back(after); int n = list.Last - list.First; list.push_back(list.First[3]); CHECK(list.Last - list.First == n + 1 && list.First[n] == 3007 && list.First[n - 1] == (n > 40 ? after : 39007 % 65536)); list.First[n + 1] = 0x55; list.push_back(65535); CHECK(list.First[n + 1] == 65535 && list.First[0] == 7);
    if (g_bad) { printf("009b4a20 FAIL\n"); return 1; }
    printf("009b4a20_TEST PASS\n");
    return 0;
}
