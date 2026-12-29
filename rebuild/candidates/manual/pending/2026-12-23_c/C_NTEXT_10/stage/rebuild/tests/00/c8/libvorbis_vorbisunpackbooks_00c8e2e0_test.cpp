// Behaviour test for 0x00C8E2E0 _vorbis_unpack_books(vi, opb) of info.c, reached through vorbis_synthesis_headerin: the setup header, linked with the row object.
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

// One setup header: two books, a time entry, two floors, three residues, a mapping and two modes. bad: the field to spoil.
static int Setup(int bad)
{
    Begin(5, "vorbis"); g_info = 0;
    Put(1, 8); if (bad == 1) { g_badbook = 1; return Run(0); }
    Put(0, 6); Put(bad == 2 ? 1 : 0, 16); if (bad == 2) return Run(0);
    Put(1, 6); Put(1, 16); Put(bad == 3 ? 2 : 0, 16); if (bad == 3) return Run(0); if (bad == 4) { g_null = (void*)0x10; return Run(0); }
    Put(2, 6); Put(2, 16); Put(0, 16); Put(bad == 5 ? 3 : 1, 16); if (bad == 5) return Run(0); if (bad == 6) { g_null = (void*)0x21; return Run(0); }
    Put(0, 6); Put(bad == 7 ? 1 : 0, 16); if (bad == 7) return Run(0); if (bad == 8) { g_null = (void*)0x30; return Run(0); }
    Put(1, 6); Put(0, 1); Put(0, 16); Put(0, 16); Put(0, 8); Put(1, 1); Put(bad == 9 ? 1 : 0, 16); Put(bad == 10 ? 1 : 0, 16); Put(bad == 11 ? 1 : 0, 8);
    if (bad >= 9 && bad <= 11) return Run(0);
    Put(bad == 12 ? 0 : 1, 1); return Run(0);
}

int main()
{
    char vendor[1] = { 0 }; s_vi.rate = 44100; s_vc.vendor = vendor; s_vi.codec_setup = 0;
    Begin(5, "vorbis"); bool ok = Run(0) == -129;                             // no setup to fill
    s_vi.codec_setup = &s_ci; int i;
    for (i = 1; i <= 12; ++i) ok &= Setup(i) == -133 && g_info == 1;          // every bad field clears the info
    memset(&s_ci, 0, sizeof(s_ci));
    ok &= Setup(0) == 0 && g_info == 0 && g_books == 2;
    ok &= s_ci.books == 2 && s_ci.floors == 2 && s_ci.residues == 3 && s_ci.maps == 1 && s_ci.modes == 2 && s_ci.book_param[0] && s_ci.book_param[1] && !s_ci.book_param[2];
    ok &= s_ci.floor_type[0] == 1 && s_ci.floor_param[0] == (void*)0x11 && s_ci.floor_param[1] == (void*)0x10 && s_ci.map_param[0] == (void*)0x30;
    ok &= s_ci.residue_type[0] == 2 && s_ci.residue_param[0] == (void*)0x22 && s_ci.residue_param[1] == (void*)0x20 && s_ci.residue_param[2] == (void*)0x21;
    ok = ok && s_ci.mode_param[0]->blockflag == 0 && s_ci.mode_param[1]->blockflag == 1 && s_ci.mode_param[1]->mapping == 0;
    std::printf(ok ? "00c8e2e0_TEST PASS\n" : "00c8e2e0_TEST FAIL\n");
    return ok ? 0 : 1;
}
