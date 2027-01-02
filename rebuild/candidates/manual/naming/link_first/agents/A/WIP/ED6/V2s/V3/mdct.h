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
        if (!Near(out[k], SIGN_F sum * 4 / n)) return false;
    }
    mdct_backward(&l, out, back);
    for (i = 0; i < n; ++i) {
        double sum = 0; for (k = 0; k < n / 2; ++k) sum += out[k] * std::cos(2 * Pi / n * (i + 0.5 + n / 4) * (k + 0.5));
        if (!Near(back[i], SIGN_B sum)) return false;
    }
    return true;
}
