// Behaviour test for 0x00A5C300 NVectorMath::GFClear4DVectors(dst, count, value): the SSE loop and the plain one, linked with the row object.
#include <cstdio>
class C4DVector { public: float X, Y, Z, W; };
extern bool GEnableSIMD; bool GEnableSIMD = false;
static int g_fill = 0; static bool g_same = false;
namespace std {
template <class O, class N, class T> O __fastcall fill_n(O first, N n, const T& value);
template <> C4DVector* __fastcall fill_n(C4DVector* first, unsigned long n, const C4DVector& value)   // stub: 0x00A5C510
{
    ++g_fill; g_same = value.X == 1.0f && value.W == 4.0f; for (; n > 0; --n) *first++ = value; return first;
}
}
namespace NVectorMath { void GFClear4DVectors(C4DVector* dst, unsigned long count, const C4DVector& value); }   // the row

int main()
{
    static float raw[4 * 7]; C4DVector* v = (C4DVector*)(((unsigned long)raw + 15) & ~15ul); C4DVector value = { 1.0f, 2.0f, 3.0f, 4.0f }; int i, pass; bool ok = true;
    for (pass = 0; pass < 2; ++pass) {
        GEnableSIMD = pass != 0; for (i = 0; i < 5; ++i) v[i].X = v[i].Y = v[i].Z = v[i].W = 9.0f;
        NVectorMath::GFClear4DVectors(v + 1, 3, value);
        for (i = 0; i < 5; ++i) ok &= i >= 1 && i < 4 ? v[i].X == 1.0f && v[i].Y == 2.0f && v[i].Z == 3.0f && v[i].W == 4.0f : v[i].X == 9.0f && v[i].W == 9.0f;
        NVectorMath::GFClear4DVectors(v, 0, value);
        ok &= v[0].X == 9.0f;
    }
    ok &= g_fill == 2 && g_same;
    std::printf(ok ? "00a5c300_TEST PASS\n" : "00a5c300_TEST FAIL\n");
    return ok ? 0 : 1;
}
