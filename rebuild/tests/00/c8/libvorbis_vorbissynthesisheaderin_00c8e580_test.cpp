// Behaviour test for 0x00C8E580 vorbis_synthesis_headerin(vi, vc, op) of info.c: the three header packets, linked with the row object.
#include <cstdio>
#include <cstring>
#include <cstdlib>

struct oggpack_buffer { long endbyte; int endbit; unsigned char* buffer; unsigned char* ptr; long storage; };
struct ogg_packet { unsigned char* packet; long bytes; long b_o_s; long e_o_s; __int64 granulepos; __int64 packetno; };
struct vorbis_info { int version; int channels; long rate; long bitrate_upper; long bitrate_nominal; long bitrate_lower; long bitrate_window; void* codec_setup; };
struct vorbis_comment { char** user_comments; int* comment_lengths; int comments; char* vendor; };
struct vorbis_info_mode { int blockflag, windowtype, transformtype, mapping; };
struct codec_setup_info { long blocksizes[2]; int modes, maps, floors, residues, books, psys; vorbis_info_mode* mode_param[64]; int map_type[64]; void* map_param[64];
    int floor_type[64]; void* floor_param[64]; int residue_type[64]; void* residue_param[64]; void* book_param[256]; };
static long g_in[200]; static int g_want[200]; static int g_count = 0, g_pos = 0; static bool g_bitsok = true; static oggpack_buffer* g_opb = 0;
static unsigned char* g_packet = 0; static int g_bytes = 0, g_info = 0, g_comment = 0, g_books = 0, g_badbook = -1; static void* g_null = 0;
static void Put(long value, int bits) { g_in[g_count] = value; g_want[g_count] = bits; ++g_count; }
extern "C" void __fastcall oggpack_readinit(oggpack_buffer* b, unsigned char* buf, int bytes) { g_opb = b; g_packet = buf; g_bytes = bytes; }   // stubs
extern "C" long __fastcall oggpack_read(oggpack_buffer* b, int bits)          // hands out the prepared fields and checks their widths
{
    if (g_pos >= g_count) { g_bitsok = false; return -1; }
    g_bitsok &= g_want[g_pos] == bits && b == g_opb;
    return g_in[g_pos++];
}
extern "C" void __fastcall vorbis_info_clear(vorbis_info*) { ++g_info; }
extern "C" void __fastcall vorbis_comment_clear(vorbis_comment*) { ++g_comment; }
extern "C" int __fastcall vorbis_staticbook_unpack(oggpack_buffer* b, void* book) { g_bitsok &= b == g_opb && book != 0; return g_books++ == g_badbook ? -1 : 0; }
extern "C" void* (__cdecl* _imp__calloc)(size_t, size_t) = calloc;            // the import the row calls through
struct SFunc { void* pack; void* (__fastcall* unpack)(vorbis_info*, oggpack_buffer*); };
#define UNPACK(name, id) static void* __fastcall name(vorbis_info*, oggpack_buffer* b) { g_bitsok &= b == g_opb; return g_null == (void*)id ? 0 : (void*)id; } static SFunc s_##name = { 0, name };
UNPACK(Floor0, 0x10) UNPACK(Floor1, 0x11) UNPACK(Res0, 0x20) UNPACK(Res1, 0x21) UNPACK(Res2, 0x22) UNPACK(Map0, 0x30)
extern "C" { SFunc* _floor_P[2] = { &s_Floor0, &s_Floor1 }; SFunc* _residue_P[3] = { &s_Res0, &s_Res1, &s_Res2 }; SFunc* _mapping_P[1] = { &s_Map0 }; }
extern "C" int __fastcall vorbis_synthesis_headerin(vorbis_info* vi, vorbis_comment* vc, ogg_packet* op);

static unsigned char s_bytes[4]; static vorbis_info s_vi; static vorbis_comment s_vc; static codec_setup_info s_ci;
static void Begin(int type, const char* magic) { g_count = g_pos = g_info = g_comment = g_books = 0; g_badbook = -1; g_null = 0; Put(type, 8); while (*magic) Put(*magic++, 8); }
static int Run(int first) { ogg_packet op = { s_bytes, 4, first, 0, 0, 0 }; int r = vorbis_synthesis_headerin(&s_vi, &s_vc, &op); return g_pos == g_count && g_bitsok && g_packet == s_bytes && g_bytes == 4 ? r : 1000 + r; }

int main()
{
    s_vi.codec_setup = &s_ci;
    bool ok = vorbis_synthesis_headerin(&s_vi, &s_vc, 0) == -133;
    Begin(1, "vorbiz"); ok &= Run(1) == -132;                                 // not vorbis
    Begin(1, "vorbis"); ok &= Run(0) == -133;                                 // the first header, but not the first packet
    Begin(3, "vorbis"); ok &= Run(0) == -133;                                 // the comments before the info
    Begin(5, "vorbis"); ok &= Run(0) == -133;
    Begin(1, "vorbis"); Put(0, 32); Put(2, 8); Put(44100, 32); Put(3, 32); Put(4, 32); Put(5, 32); Put(8, 4); Put(11, 4); Put(1, 1);
    ok &= Run(1) == 0 && s_vi.channels == 2 && s_vi.rate == 44100 && s_vi.bitrate_upper == 3 && s_vi.bitrate_nominal == 4 && s_vi.bitrate_lower == 5 && s_ci.blocksizes[0] == 256 && s_ci.blocksizes[1] == 2048;
    Begin(1, "vorbis"); ok &= Run(1) == -133;                                 // a second info header
    Begin(5, "vorbis"); ok &= Run(0) == -133;                                 // the books before the comments
    Begin(3, "vorbis"); Put(1, 32); Put('X', 8); Put(0, 32); Put(1, 1); ok &= Run(0) == 0 && s_vc.vendor && strcmp(s_vc.vendor, "X") == 0 && s_vc.comments == 0;
    Begin(5, "vorbis"); g_badbook = 0; Put(0, 8); ok &= Run(0) == -133 && g_books == 1 && g_info == 1;     // reaches the books
    Begin(7, "vorbis"); ok &= Run(0) == -133 && g_info == 0 && g_comment == 0;
    std::printf(ok ? "00c8e580_TEST PASS\n" : "00c8e580_TEST FAIL\n");
    return ok ? 0 : 1;
}
