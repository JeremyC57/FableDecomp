// Behaviour test for 0x00568150 std::vector<int>::_M_insert_overflow, linked with the row's object: new room for size + max(size, fill), the elements before the place, fill copies of the value, the elements behind it (not with atEnd); the old room is freed.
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
extern "C" void __cdecl free(void* p) { if (p) LOG('F', p, 0, 0); }       // records only: nothing is given back, nothing freed is read
extern "C" void __fastcall InsertOverflow(SVector* self, void*, int* place, const int& value, const char*, unsigned int fill, int atEnd);
#pragma NAME("@InsertOverflow@28", "?_M_insert_overflow@?$vector@HV?$allocator@H@std@@@std@@IAEXPAHABHABU__true_type@2@I_N@Z")

int main()
{
    static int old[8]; int value = 77; SVector v;
    for (int n = 0; n <= 5; ++n) for (int at = 0; at <= n; ++at) for (int fill = 0; fill <= 7; ++fill) for (int end = 0; end < 2; ++end) {
        if (n + fill == 0) continue;
        g_case = n * 1000 + at * 100 + fill * 10 + end; g_calls = 0; int i;
        for (i = 0; i < 8; ++i) old[i] = 10 + i;
        v.Start = old; v.Finish = old + n; v.End = old + n;
        InsertOverflow(&v, 0, old + at, value, 0, fill, end);
        int size = at + fill + (end ? 0 : n - at), room = n + (n > fill ? n : fill);
        CHECK(v.Start != old && v.Finish == v.Start + size && v.End == v.Start + room && _msize(v.Start) == room * 4u);
        CHECK(g_calls == 1 && IS(0, 'F', old, 0, 0));
        for (i = 0; i < size; ++i) CHECK(v.Start[i] == (i < at ? 10 + i : i < at + fill ? 77 : 10 + i - fill));
        for (i = 0; i < 8; ++i) CHECK(old[i] == 10 + i);
    }
    g_calls = 0; g_case = 1; v.Start = v.Finish = v.End = 0;             // the first element of an empty vector
    InsertOverflow(&v, 0, 0, value, 0, 1, 1);
    CHECK(g_calls == 0 && v.Start && v.Finish == v.Start + 1 && v.End == v.Start + 1 && *v.Start == 77);
    puts("00568150_TEST PASS");
    return 0;
}
