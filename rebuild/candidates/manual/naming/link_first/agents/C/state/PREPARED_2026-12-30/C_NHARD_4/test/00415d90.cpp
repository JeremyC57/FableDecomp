// Behaviour test for 0x00415D90 CDefString::ToWideString, linked with the row's object: the string of the definition table at the position of the object is made wide in the place of the result and destroyed after that; the object stays the same.
#include <stdio.h>
#include <string.h>

#define NAME(plain, full) comment(linker, "/alternatename:" plain "=" full)     // the plain name stands for the full one of the engine
static int g_case;
#define CHECK(c) do { if (!(c)) { printf("FAIL line %d: %s (case %d, %d calls)\n", __LINE__, #c, g_case, g_calls); return 1; } } while (0)
struct SCall { int What; long A, B, C; };                               // a call of the row, in its order
static SCall g_call[256]; static int g_calls;
static void Log(int what, long a, long b, long c) { SCall& r = g_call[g_calls++ % 256]; r.What = what; r.A = a; r.B = b; r.C = c; }
#define LOG(what, a, b, c) Log(what, (long)(a), (long)(b), (long)(c))
static bool Is(int i, int what, long a, long b, long c) { const SCall& r = g_call[i]; return i < g_calls && r.What == what && r.A == a && r.B == b && r.C == c; }
#define IS(i, what, a, b, c) Is(i, what, (long)(a), (long)(b), (long)(c))
static void FillStack() { unsigned char area[1024]; memset(area, 0x5a, sizeof area); }     // what the row reads without writing it is 0x5A
extern "C" int TableStart = 0; static long g_live;
extern "C" void* __fastcall GetString(void* self, void*, long* result, long position) { LOG(self == &TableStart ? 'G' : '?', position, 0, 0); *result = position ^ 0x1234; ++g_live; return result; }
extern "C" void* __fastcall ToWide(long* self, void*, long* result) { LOG('W', *self, result, g_live); *result = *self + 7; return result; }
extern "C" void __fastcall Destroy(long* self) { LOG('D', *self, 0, 0); --g_live; *self = 0x5a5a5a5a; }
#pragma NAME("?GDefStringTable@@3VCDefStringTable@@A", "_TableStart")
#pragma NAME("?GetString@CDefStringTable@@QBE?AVCCharString@@J@Z", "@GetString@16")
#pragma NAME("?ToWideString@CCharString@@QBE?AVCWideString@@XZ", "@ToWide@12")
#pragma NAME("??1CCharString@@QAE@XZ", "@Destroy@4")
extern "C" void* __fastcall ToWideString(const long* self, void*, long* result);
#pragma NAME("@ToWideString@12", "?ToWideString@CDefString@@QBE?AVCWideString@@XZ")

int main()
{
    static const long POSITIONS[] = { -1, 0, 1, 42, 32767, 0x7fffffff };
    for (int i = 0; i < 6; ++i) {
        long self[3] = { 0x5a5a5a5a, POSITIONS[i], 0x5a5a5a5a }, result[3] = { 0x5a5a5a5a, 0, 0x5a5a5a5a }; g_case = i; g_calls = 0; g_live = 0; long text = POSITIONS[i] ^ 0x1234;
        FillStack(); void* back = ToWideString(self + 1, 0, result + 1);
        CHECK(g_calls == 3 && IS(0, 'G', POSITIONS[i], 0, 0) && IS(1, 'W', text, result + 1, 1) && IS(2, 'D', text, 0, 0) && g_live == 0);
        CHECK(back == result + 1 && result[1] == text + 7 && result[0] == 0x5a5a5a5a && result[2] == 0x5a5a5a5a && self[0] == 0x5a5a5a5a && self[1] == POSITIONS[i] && self[2] == 0x5a5a5a5a);
    }
    puts("00415d90_TEST PASS");
    return 0;
}
