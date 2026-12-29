// Behaviour test for 0x00C9EC40 mapping0_pack(vi, vm, opb) of libvorbis mapping0.c, linked with the row object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
struct oggpack_buffer; struct SInfo { int version, channels; long rate, bitrate[4]; void* codec_setup; };
struct SMapping { int submaps, chmuxlist[256], floorsubmap[16], residuesubmap[16], coupling_steps, coupling_mag[256], coupling_ang[256]; };
static oggpack_buffer* const g_opb = (oggpack_buffer*)0x1230; static int g_n = 0; static bool g_ok = true;

static int g_value[64], g_bits[64];
extern "C" void __fastcall oggpack_write(oggpack_buffer* opb, unsigned long value, int bits) { g_ok &= opb == g_opb; if (g_n < 64) { g_value[g_n] = value; g_bits[g_n] = bits; } ++g_n; }
extern "C" void __fastcall mapping0_pack(SInfo* vi, void* vm, oggpack_buffer* opb);   // the row
static bool Is(const int* want, int n) { bool ok = g_n == n; for (int i = 0; ok && i < n; ++i) ok = g_value[i] == want[2 * i] && g_bits[i] == want[2 * i + 1]; return ok; }

int main()
{
    static SInfo vi; static SMapping m; vi.channels = 5;
    m.submaps = 2; m.coupling_steps = 2; m.coupling_mag[0] = 0; m.coupling_ang[0] = 1; m.coupling_mag[1] = 2; m.coupling_ang[1] = 4;
    for (int i = 0; i < 5; ++i) m.chmuxlist[i] = i & 1; m.floorsubmap[0] = 7; m.floorsubmap[1] = 8; m.residuesubmap[0] = 9; m.residuesubmap[1] = 10;
    mapping0_pack(&vi, &m, g_opb);
    static const int full[] = { 1,1, 1,4, 1,1, 1,8, 0,3, 1,3, 2,3, 4,3, 0,2, 0,4, 1,4, 0,4, 1,4, 0,4, 0,8, 7,8, 9,8, 0,8, 8,8, 10,8 };   // ilog(5) = 3 bits
    bool ok = Is(full, 20);
    g_n = 0; m.submaps = 1; m.coupling_steps = 0; mapping0_pack(&vi, &m, g_opb);
    static const int plain[] = { 0,1, 0,1, 0,2, 0,8, 7,8, 9,8 }; ok &= Is(plain, 6);
    g_n = 0; m.coupling_steps = 1; vi.channels = 256; mapping0_pack(&vi, &m, g_opb);
    ok &= g_n == 9 && g_bits[3] == 8 && g_bits[4] == 8 && g_ok;
    std::printf(ok ? "00c9ec40_TEST PASS\n" : "00c9ec40_TEST FAIL\n");
    return ok ? 0 : 1;
}
