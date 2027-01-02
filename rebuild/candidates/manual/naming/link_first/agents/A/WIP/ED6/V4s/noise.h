// ---- The row's own object, with the real bark_noise_hybridmp 0x00C931D0 (static in psy.c). The expected curve is worked out here directly: for each
// line the straight line that fits its window best, weighted by the square of the level; the real function keeps running sums for it.
namespace row {
struct Psy { int Block; float AthAdjust, AthMax, ToneMaster[3], CenterBoost, Decay, AbsLimit, ToneAtt[17]; int NoiseMask; float MaxSupp, Low, High; int LowMin, HighMin, Fixed; float NoiseOff[3][17], Compand[40]; float MaxCurve; int Channel, Point, Start, Partition; double Threshold; };
struct Look { int N; Psy* Vi; float*** Tone; float** Offsets; float* Ath; long* Octave; long* Bark; long First, Shift; int Lines, Total; long Rate; };
}
extern "C" void __fastcall _vp_noisemask(row::Look* p, float* logmdct, float* logmask);
namespace row {
enum { MOST = 96 };
struct Line { double Level, Slope; double At(int x) const { return Level + Slope * x; } };
static Line Fit(const float* f, double offset, int first, int last)      // samples first .. last; below 0 the curve is mirrored
{
    double n = 0, mx = 0, my = 0, xx = 0, xy = 0; int k;
    for (k = first; k <= last; ++k) { double y = f[k < 0 ? -k : k] + offset, w; if (y < 1) y = 1; w = y * y; n += w; mx += w * k; my += w * y; }
    mx /= n; my /= n;
    for (k = first; k <= last; ++k) { double y = f[k < 0 ? -k : k] + offset, w; if (y < 1) y = 1; w = y * y; xx += w * (k - mx) * (k - mx); xy += w * (k - mx) * (y - my); }
    Line l; l.Slope = xy / xx; l.Level = my - l.Slope * mx; return l;
}
static void Noise(int n, const long* b, const float* f, double* noise, double offset, int fixed)
{
    Line l = { 0, 0 }; int i;
    for (i = 0; i < n; ++i) { int lo = (int)(b[i] >> 16), hi = (int)(b[i] & 0xffff); if (hi < n) l = Fit(f, offset, lo < 0 ? lo : lo + 1, hi); double r = l.At(i); noise[i] = (r < 0 ? 0 : r) - offset; }
    if (fixed > 0) for (i = 0; i < n; ++i) { int hi = i + fixed / 2, lo = hi - fixed; if (hi < n) l = Fit(f, offset, lo < 0 ? lo : lo + 1, hi); if (l.At(i) - offset < noise[i]) noise[i] = l.At(i) - offset; }
}
static bool Case(int n, int below, int above, int fixed, int seed)
{
    static Psy vi; Look p; long bark[MOST]; float spectrum[MOST], was[MOST], mask[MOST + 1], rest[MOST]; double first[MOST], second[MOST]; int i;
    std::memset(&p, 0, sizeof p); std::memset(&vi, 0, sizeof vi); p.N = n; p.Vi = &vi; p.Bark = bark; vi.Fixed = fixed;
    for (i = 0; i < 40; ++i) vi.Compand[i] = 100.0f + 3.0f * i;
    for (i = 0; i < n; ++i) { bark[i] = ((long)(i - below) << 16) + (i + above); was[i] = spectrum[i] = -60.0f + 20.0f * seed + ((i * 29 + i * i % 13 * seed) % 31) + (seed == 3 && i % 24 > 11 ? 120.0f : 0.0f); }
    mask[n] = 777.0f; _vp_noisemask(&p, spectrum, mask);
    Noise(n, bark, was, first, 140.0, -1); for (i = 0; i < n; ++i) rest[i] = (float)(was[i] - first[i]); Noise(n, bark, rest, second, 0.0, fixed);
    for (i = 0; i < n; ++i) {
        double work = (double)was[i] - rest[i]; int a = (int)(second[i] + 0.48), b = (int)(second[i] + 0.52); a = a > 39 ? 39 : a < 0 ? 0 : a; b = b > 39 ? 39 : b < 0 ? 0 : b;
        if (spectrum[i] != was[i] || std::fabs(mask[i] - (work + vi.Compand[a])) > 0.02 && std::fabs(mask[i] - (work + vi.Compand[b])) > 0.02) return false;
    }
    return mask[n] == 777.0f;
}
static bool RowObject()
{
    for (int seed = 0; seed < 4; ++seed) if (!Case(64, 6, 6, -1, seed) || !Case(64, 6, 6, 8, seed) || !Case(96, 9, 4, 13, seed) || !Case(35, 3, 10, 0, seed)) return false;
    return true;
}
}
