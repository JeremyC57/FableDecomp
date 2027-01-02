// Behaviour test for mdct_butterfly_generic (0x00C9C2F0): the unrolled Xiph body against a loop-form reference,
// with a trig stride (trigint) larger than 1.
#include <cstdio>
#include <cmath>
// ---- The row's own object (the chain of mdct.c). The function is static there, so the test goes through its caller: the forward transform,
// whose result is the plain sum of the definition.
namespace row {
struct Lookup { int N, Log2N; float* Trig; int* Reverse; float Scale; };
}
extern "C" void __fastcall mdct_forward(row::Lookup* init, float* in, float* out);
extern "C" void __fastcall mdct_backward(row::Lookup* init, float* in, float* out);
namespace row {
static const double Pi = 3.14159265358979323846;
static float trig[2048 + 512], in[2048], out[2048], back[2048]; static int reverse[512];
static void Tables(Lookup& l, int n, int log2n)               // as mdct_init 0x00C9BCD0 makes them
{
    int i, j, n2 = n / 2, mask = (1 << (log2n - 1)) - 1, msb = 1 << (log2n - 2);
    l.N = n; l.Log2N = log2n; l.Trig = trig; l.Reverse = reverse; l.Scale = 4.0f / n;
    for (i = 0; i < n / 4; ++i) {
        trig[i * 2] = (float)std::cos(Pi / n * 4 * i); trig[i * 2 + 1] = (float)-std::sin(Pi / n * 4 * i);
        trig[n2 + i * 2] = (float)std::cos(Pi / (2 * n) * (2 * i + 1)); trig[n2 + i * 2 + 1] = (float)std::sin(Pi / (2 * n) * (2 * i + 1));
    }
    for (i = 0; i < n / 8; ++i) { trig[n + i * 2] = (float)(std::cos(Pi / n * (4 * i + 2)) * .5); trig[n + i * 2 + 1] = (float)(-std::sin(Pi / n * (4 * i + 2)) * .5); }
    for (i = 0; i < n / 8; ++i) { int acc = 0; for (j = 0; msb >> j; ++j) if ((msb >> j) & i) acc |= 1 << j; reverse[i * 2] = ((~acc) & mask) - 1; reverse[i * 2 + 1] = acc; }
}
static bool Near(double a, double b) { return std::fabs(a - b) < 2e-4; }
static bool Transform(int n, int log2n)
{
    Lookup l; int i, k; Tables(l, n, log2n);
    for (i = 0; i < n; ++i) in[i] = (float)((i * 37 + i * i % 11) % 29) / 29.0f - 0.4f;
    mdct_forward(&l, in, out);
    for (k = 0; k < n / 2; ++k) {
        double sum = 0; for (i = 0; i < n; ++i) sum += in[i] * std::cos(2 * Pi / n * (i + 0.5 + n / 4) * (k + 0.5));
        if (!Near(out[k],  sum * 4 / n)) return false;
    }
    mdct_backward(&l, out, back);
    for (i = 0; i < n; ++i) {
        double sum = 0; for (k = 0; k < n / 2; ++k) sum += out[k] * std::cos(2 * Pi / n * (i + 0.5 + n / 4) * (k + 0.5));
        if (!Near(back[i],  sum)) return false;
    }
    return true;
}
// from 256 points on the transform has stages of this function, each with its own step through the table
static bool RowObject() { return Transform(256, 8) && Transform(512, 9) && Transform(2048, 11); }
}   // namespace row

// ---- the model
namespace model {
static void mdct_butterfly_generic(float* T, float* x, int points, int trigint)
{
    float* x1 = x + points - 8;
    float* x2 = x + (points >> 1) - 8;
    float r0, r1;
    do {
        r0 = x1[6] - x2[6]; r1 = x1[7] - x2[7]; x1[6] += x2[6]; x1[7] += x2[7];
        x2[6] = r1 * T[1] + r0 * T[0]; x2[7] = r1 * T[0] - r0 * T[1];
        T += trigint;
        r0 = x1[4] - x2[4]; r1 = x1[5] - x2[5]; x1[4] += x2[4]; x1[5] += x2[5];
        x2[4] = r1 * T[1] + r0 * T[0]; x2[5] = r1 * T[0] - r0 * T[1];
        T += trigint;
        r0 = x1[2] - x2[2]; r1 = x1[3] - x2[3]; x1[2] += x2[2]; x1[3] += x2[3];
        x2[2] = r1 * T[1] + r0 * T[0]; x2[3] = r1 * T[0] - r0 * T[1];
        T += trigint;
        r0 = x1[0] - x2[0]; r1 = x1[1] - x2[1]; x1[0] += x2[0]; x1[1] += x2[1];
        x2[0] = r1 * T[1] + r0 * T[0]; x2[1] = r1 * T[0] - r0 * T[1];
        T += trigint;
        x1 -= 8; x2 -= 8;
    } while (x2 >= x);
}
static int Model()
{
    const int points = 64;
    const int trigint = 8;
    float x[points], ref[points], T[trigint * (points / 2) + 2];
    int i;
    for (i = 0; i < points; i++) x[i] = ref[i] = (float)((i * 5) % 11) - 4.0f + 0.125f * i;
    for (i = 0; i < trigint * (points / 2) + 2; i++) T[i] = (float)std::sin(0.07 * i + 0.3);
    // reference: pairs walk down from the top of each half; pair number n (0 = topmost) uses T[n * trigint]
    int half = points / 2;
    for (int n = 0; n < half / 2; n++) {
        int lo = half - 2 - 2 * n, hi = points - 2 - 2 * n;
        const float* t = T + n * trigint;
        float r0 = ref[hi] - ref[lo], r1 = ref[hi + 1] - ref[lo + 1];
        ref[hi] += ref[lo]; ref[hi + 1] += ref[lo + 1];
        ref[lo] = r1 * t[1] + r0 * t[0]; ref[lo + 1] = r1 * t[0] - r0 * t[1];
    }
    mdct_butterfly_generic(T, x, points, trigint);
    for (i = 0; i < points; i++)
        if (std::fabs(x[i] - ref[i]) > 1e-4f) { std::printf("00c9c2f0_TEST FAIL\n"); return 1; }
    std::printf("00c9c2f0_TEST PASS\n");
    return 0;
}
}   // namespace model
int main()
{
    if (!row::RowObject()) { std::printf("00c9c2f0_TEST FAIL (object)\n"); return 1; }
    return model::Model();
}
