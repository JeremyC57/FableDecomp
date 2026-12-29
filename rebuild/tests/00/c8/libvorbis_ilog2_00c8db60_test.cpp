// Behaviour test for 0x00C8DB60 the ilog2 of info.c: the bit length of v - 1; reached through the two block sizes of _vorbis_pack_info, linked with the row object.
#include <cstdio>

struct oggpack_buffer { long endbyte; int endbit; unsigned char* buffer; unsigned char* ptr; long storage; };
static unsigned long g_value[80]; static int g_bits[80]; static int g_n = 0; static oggpack_buffer* g_opb = 0; static bool g_same = true;
extern "C" void __fastcall oggpack_write(oggpack_buffer* b, unsigned long value, int bits)   // stub: records the fields
{
    if (g_n == 0) g_opb = b; else g_same &= g_opb == b;
    if (g_n < 80) { g_value[g_n] = value; g_bits[g_n] = bits; }
    ++g_n;
}
static bool Field(int i, unsigned long value, int bits) { return i < g_n && g_value[i] == value && g_bits[i] == bits; }
struct vorbis_info { int version; int channels; long rate; long bitrate_upper; long bitrate_nominal; long bitrate_lower; long bitrate_window; void* codec_setup; };
extern "C" int __cdecl _vorbis_pack_info_caller(oggpack_buffer* opb, vorbis_info* vi);

static unsigned long Log(long size)
{
    static oggpack_buffer opb; long sizes[8] = { size, 64 }; vorbis_info vi = { 0, 2, 44100, 0, 0, 0, 0, sizes };
    g_n = 0;
    _vorbis_pack_info_caller(&opb, &vi);
    return g_n == 16 && g_bits[13] == 4 && g_value[14] == 6 ? g_value[13] : 99;   // 1 type, 6 letters, 6 fields, then the two sizes
}

int main()
{
    bool ok = Log(0) == 0 && Log(1) == 0 && Log(2) == 1 && Log(3) == 2 && Log(4) == 2 && Log(5) == 3
        && Log(256) == 8 && Log(257) == 9 && Log(2048) == 11 && Log(8192) == 13;
    std::printf(ok ? "00c8db60_TEST PASS\n" : "00c8db60_TEST FAIL\n");
    return ok ? 0 : 1;
}
