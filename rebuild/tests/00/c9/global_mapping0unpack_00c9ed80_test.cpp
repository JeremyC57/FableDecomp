// Behaviour test for 0x00C9ED80 mapping0_unpack(vi, opb) of libvorbis mapping0.c, linked with the row object.
#include <cstdio>
#include <cstdlib>
#include <cstring>
struct oggpack_buffer; struct SInfo { int version, channels; long rate, bitrate[4]; void* codec_setup; };
struct SMapping { int submaps, chmuxlist[256], floorsubmap[16], residuesubmap[16], coupling_steps, coupling_mag[256], coupling_ang[256]; };
static oggpack_buffer* const g_opb = (oggpack_buffer*)0x1230; static int g_n = 0; static bool g_ok = true;

static const int* g_in; static int g_count = 0, g_freed = 0;                   // pairs value, bits
extern "C" long __fastcall oggpack_read(oggpack_buffer* opb, int bits) { g_ok &= opb == g_opb && g_n < g_count && g_in[2 * g_n + 1] == bits; return g_n < g_count ? g_in[2 * g_n++] : -1; }
extern "C" void __fastcall mapping0_free_info(void* info) { ++g_freed; free(info); }
extern "C" void* __fastcall mapping0_unpack(SInfo* vi, oggpack_buffer* opb);   // the row
static SInfo g_vi;
static SMapping* Read(const int* in, int n) { g_in = in; g_count = n; g_n = 0; g_freed = 0; return (SMapping*)mapping0_unpack(&g_vi, g_opb); }

int main()
{
    static int setup[16]; setup[4] = 9; setup[5] = 11; g_vi.codec_setup = setup; g_vi.channels = 5;                                  // 9 floors, 11 residues
    static int full[] = { 1,1, 1,4, 1,1, 1,8, 0,3, 1,3, 2,3, 4,3, 0,2, 0,4, 1,4, 0,4, 1,4, 0,4, 0,8, 7,8, 9,8, 0,8, 8,8, 10,8 };
    SMapping* m = Read(full, 20); int i;
    bool ok = m && g_n == 20 && g_freed == 0 && m->submaps == 2 && m->coupling_steps == 2 && m->coupling_mag[1] == 2 && m->coupling_ang[1] == 4 && m->coupling_mag[2] == 0;
    for (i = 0; ok && i < 6; ++i) ok = m->chmuxlist[i] == (i < 5 ? i & 1 : 0);
    ok = ok && m->floorsubmap[0] == 7 && m->floorsubmap[1] == 8 && m->residuesubmap[0] == 9 && m->residuesubmap[1] == 10; free(m);
    static const int wrong[8][2] = { { 5, 0 }, { 7, 5 }, { 6, -1 }, { 8, 1 }, { 10, 2 }, { 15, 9 }, { 19, 11 }, { 5, 5 } };           // position, value
    for (i = 0; i < 8; ++i) { int keep = full[2 * wrong[i][0]]; full[2 * wrong[i][0]] = wrong[i][1]; ok &= Read(full, 20) == 0 && g_freed == 1 && g_n <= 20; full[2 * wrong[i][0]] = keep; }
    static const int plain[] = { 0,1, 0,1, 0,2, 0,8, 8,8, 10,8 }; m = Read(plain, 6); ok = ok && m && m->submaps == 1 && m->coupling_steps == 0 && m->floorsubmap[0] == 8; free(m);
    ok &= g_ok;
    std::printf(ok ? "00c9ed80_TEST PASS\n" : "00c9ed80_TEST FAIL\n");
    return ok ? 0 : 1;
}
