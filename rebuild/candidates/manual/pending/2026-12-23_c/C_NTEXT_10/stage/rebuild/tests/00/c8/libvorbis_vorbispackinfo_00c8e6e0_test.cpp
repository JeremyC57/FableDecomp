// Behaviour test for 0x00C8E6E0 _vorbis_pack_info(opb, vi) of info.c: the identification header, linked with the row object.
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

int main()
{
    static oggpack_buffer opb; long sizes[8] = { 256, 2048 }; vorbis_info vi = { 7, 2, 44100, 320, 192, 64, 5, sizes };
    bool ok = _vorbis_pack_info_caller(&opb, &vi) == 0 && g_n == 16 && g_opb == &opb && g_same;
    ok &= Field(0, 1, 8) && Field(7, 0, 32) && Field(8, 2, 8) && Field(9, 44100, 32) && Field(10, 320, 32) && Field(11, 192, 32) && Field(12, 64, 32);
    for (int i = 0; i < 6; ++i) ok &= Field(1 + i, "vorbis"[i], 8);
    ok &= Field(13, 8, 4) && Field(14, 11, 4) && Field(15, 1, 1);
    g_n = 0; vi.codec_setup = 0;
    ok &= _vorbis_pack_info_caller(&opb, &vi) == -129 && g_n == 0;
    std::printf(ok ? "00c8e6e0_TEST PASS\n" : "00c8e6e0_TEST FAIL\n");
    return ok ? 0 : 1;
}
