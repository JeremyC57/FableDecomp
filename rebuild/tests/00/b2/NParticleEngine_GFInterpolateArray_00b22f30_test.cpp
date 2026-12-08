// Behaviour test for NParticleEngine::GFInterpolateArray<unsigned long> (0x00B22F30): a copy of the row's logic on std::vector. The
// result has round-to-nearest-even(from.size()*(1-t) + to.size()*t) entries; entry i blends from[i] and to[i] (the default value stands
// in past the end of either array) as unsigned values, rounded to nearest even.
#include <stdio.h>
#include <math.h>
#include <vector>
static long RoundNear(float v) { double f = floor((double)v); double d = (double)v - f; long r = (long)f; if (d > 0.5 || (d == 0.5 && (r & 1))) ++r; return r; }
static unsigned long Blend(unsigned long a, unsigned long b, float t) { return (unsigned long)RoundNear((float)a * (1.0f - t) + (float)b * t); }
static std::vector<unsigned long> Interp(const std::vector<unsigned long>& from, const std::vector<unsigned long>& to, float t, const unsigned long& def)
{
    long fromSize = (long)from.size(), toSize = (long)to.size();
    long count = RoundNear(fromSize * (1.0f - t) + toSize * t);
    std::vector<unsigned long> result(count);
    for (long i = 0; i < count; ++i) {
        unsigned long a, b;
        if (i >= fromSize) { a = def; b = to[i]; }
        else if (i >= toSize) { a = from[i]; b = def; }
        else { a = from[i]; b = to[i]; }
        result[i] = Blend(a, b, t);
    }
    return result;
}
int main()
{
    int fails = 0;
    std::vector<unsigned long> f, g; f.push_back(10); f.push_back(20); g.push_back(30); g.push_back(40); g.push_back(50); g.push_back(60);
    unsigned long def = 0;
    std::vector<unsigned long> r = Interp(f, g, 0.5f, def);      // 2*0.5 + 4*0.5 = 3 entries
    if (r.size() != 3 || r[0] != 20 || r[1] != 30 || r[2] != 25) ++fails;
    std::vector<unsigned long> r0 = Interp(f, g, 0.0f, def);     // t = 0: copy of from
    if (r0.size() != 2 || r0[0] != 10 || r0[1] != 20) ++fails;
    std::vector<unsigned long> r1 = Interp(f, g, 1.0f, def);     // t = 1: copy of to
    if (r1.size() != 4 || r1[3] != 60) ++fails;
    std::vector<unsigned long> big; big.push_back(0xF0000000UL);  // large unsigned values survive the unsigned conversion
    std::vector<unsigned long> rb = Interp(big, big, 0.25f, def);
    if (rb.size() != 1 || rb[0] < 0xEFFFFF00UL) ++fails;
    unsigned long d7 = 7; std::vector<unsigned long> e; std::vector<unsigned long> rd = Interp(e, f, 1.0f, d7);
    if (rd.size() != 2 || rd[0] != 10 || rd[1] != 20) ++fails;
    if (fails) { printf("00b22f30_TEST FAIL %d\n", fails); return 1; }
    printf("00b22f30_TEST PASS\n");
    return 0;
}