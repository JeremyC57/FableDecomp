// Behaviour test for 0x00C8E120 _vorbis_unpack_info(vi, opb) of info.c: the identification header, linked with the row object.
#include <cstdio>

struct oggpack_buffer { long endbyte; int endbit; unsigned char* buffer; unsigned char* ptr; long storage; };
static long g_in[80]; static int g_want[80]; static int g_count = 0, g_pos = 0; static bool g_bitsok = true; static oggpack_buffer* g_opb = 0;
static void Put(long value, int bits) { g_in[g_count] = value; g_want[g_count] = bits; ++g_count; }
extern "C" long __fastcall oggpack_read(oggpack_buffer* b, int bits)   // stub: hands out the prepared fields and checks their widths
{
    if (g_pos >= g_count) { g_bitsok = false; return -1; }
    g_bitsok &= g_want[g_pos] == bits && b == g_opb;
    return g_in[g_pos++];
}
struct vorbis_info { int version; int channels; long rate; long bitrate_upper; long bitrate_nominal; long bitrate_lower; long bitrate_window; void* codec_setup; };
static int g_cleared = 0; static vorbis_info* g_which = 0;
extern "C" void __fastcall vorbis_info_clear(vorbis_info* vi) { ++g_cleared; g_which = vi; }   // stub
extern "C" int __cdecl _vorbis_unpack_info_caller(vorbis_info* vi, oggpack_buffer* opb);

static oggpack_buffer s_opb; static long s_setup[64]; static vorbis_info s_vi;
static int Run(long version, long channels, long rate, long size0, long size1, long framing)
{
    g_count = g_pos = g_cleared = 0; g_which = 0; g_opb = &s_opb; s_vi.codec_setup = s_setup;
    Put(version, 32); Put(channels, 8); Put(rate, 32); Put(320, 32); Put(192, 32); Put(-1, 32); Put(size0, 4); Put(size1, 4); Put(framing, 1);
    return _vorbis_unpack_info_caller(&s_vi, &s_opb);
}
static bool Bad(int result, int fields) { return result == -133 && g_cleared == 1 && g_which == &s_vi && g_pos == fields; }

int main()
{
    bool ok = Run(0, 2, 44100, 8, 11, 1) == 0 && g_cleared == 0 && g_pos == 9;
    ok &= s_vi.version == 0 && s_vi.channels == 2 && s_vi.rate == 44100 && s_vi.bitrate_upper == 320 && s_vi.bitrate_nominal == 192
        && s_vi.bitrate_lower == -1 && s_setup[0] == 256 && s_setup[1] == 2048;
    ok &= Run(0, 1, 1, 3, 3, 1) == 0 && s_setup[0] == 8;                 // the smallest that is good
    ok &= Run(1, 2, 44100, 8, 11, 1) == -134 && g_cleared == 0 && g_pos == 1;
    ok &= Bad(Run(0, 0, 44100, 8, 11, 1), 8) && Bad(Run(0, 2, 0, 8, 11, 1), 8);
    ok &= Bad(Run(0, 2, 44100, 2, 11, 1), 8) && Bad(Run(0, 2, 44100, 9, 8, 1), 8) && Bad(Run(0, 2, 44100, 8, 11, 0), 9);
    g_pos = 0; s_vi.codec_setup = 0;
    ok &= _vorbis_unpack_info_caller(&s_vi, &s_opb) == -129 && g_pos == 0;
    ok &= g_bitsok;
    std::printf(ok ? "00c8e120_TEST PASS\n" : "00c8e120_TEST FAIL\n");
    return ok ? 0 : 1;
}
