// Behaviour test for 00c8a7e0: ov_clear -- clear block/dsp/stream, each link's info+comment, free the link tables, clear sync, zero the file, return 0
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#pragma comment(linker,"/alternatename:?GetSize@PKCBufferedReader@@QAEKXZ=_not_called")
#pragma comment(linker,"/alternatename:?ReadBlock@PKCBufferedReader@@QAE_NPAXK@Z=_not_called")
#pragma comment(linker,"/alternatename:?Seek@PKCBufferedReader@@QAE_NJW4ESeekOrigin@@@Z=_not_called")
#pragma comment(linker,"/alternatename:?Tell@PKCBufferedReader@@QAEKXZ=_not_called")
#pragma comment(linker,"/alternatename:@__security_check_cookie@4=_not_called")
#pragma comment(linker,"/alternatename:@_analysis_output_always@32=_not_called")
#pragma comment(linker,"/alternatename:@ogg_page_continued@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_page_eos@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_page_granulepos@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_page_serialno@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_init@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_packetout@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_packetpeek@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_pagein@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_reset@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_reset_serialno@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_buffer@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_init@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_pageseek@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_reset@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_wrote@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_block_init@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_comment_init@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_info_blocksize@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_info_init@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_packet_blocksize@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_blockin@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_halfrate@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_halfrate_p@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_headerin@12=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_init@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_lapout@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_pcmout@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_read@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_restart@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_trackonly@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_window@8=_not_called")
// ---- The row's own object (the whole of vorbisfile.c), with the real places of OggVorbis_File (0x2C0 bytes). Every clear function writes down what it got.
namespace row {
struct File { void* Source; int Seekable; __int64 Offset, End; unsigned char Sync[0x1c]; int Links; void* Offsets; void* DataOffsets; void* Serials; void* Lengths; char* Vi; char* Vc; unsigned char Rest[0x270]; };
static struct { File F; unsigned char After[16]; } g_all; static File& g_file = g_all.F; static char g_log[200]; static int g_len;
static void Note(char what, const void* p, const void* base) { g_len += std::sprintf(g_log + g_len, "%c%x ", what, (unsigned)((const char*)p - (const char*)base)); }
static char g_info[3][0x20], g_comment[3][0x10], g_table[4];
static void __cdecl Free(void* p)
{
    if (p == g_info) Note('F', p, g_info); else if (p == g_comment) Note('G', p, g_comment); else Note('t', p, g_table);
}
}
extern "C" {
int __fastcall vorbis_block_clear(void* p) { row::Note('b', p, &row::g_file); return 0; }
void __fastcall vorbis_dsp_clear(void* p) { row::Note('d', p, &row::g_file); }
int __fastcall ogg_stream_clear(void* p) { row::Note('s', p, &row::g_file); return 0; }
int __fastcall ogg_sync_clear(void* p) { row::Note('y', p, &row::g_file); return 0; }
void __fastcall vorbis_info_clear(void* p) { row::Note('i', p, row::g_info); }
void __fastcall vorbis_comment_clear(void* p) { row::Note('c', p, row::g_comment); }
static int* __cdecl ErrnoPlace() { return 0; }
int* (__cdecl* _imp___errno)(void) = ErrnoPlace; double (__cdecl* _imp__floor)(double) = std::floor; void (__cdecl* _imp__free)(void*) = row::Free;                  // the imports
void not_called() { std::printf("unexpected call\n"); std::exit(9); }
int __fastcall ov_clear(row::File* vf);
}
namespace row {
static bool Run(int links, bool info, int tables, const char* wanted)        // tables: bit 0 offsets, 1 dataoffsets, 2 serialnos, 3 pcmlengths
{
    std::memset(&g_all, 0x55, sizeof g_all); g_file.Links = links; g_file.Vi = info ? g_info[0] : 0; g_file.Vc = g_comment[0]; g_len = 0; g_log[0] = 0;
    g_file.Offsets = tables & 1 ? g_table : 0; g_file.DataOffsets = tables & 2 ? g_table + 1 : 0; g_file.Serials = tables & 4 ? g_table + 2 : 0; g_file.Lengths = tables & 8 ? g_table + 3 : 0;
    if (ov_clear(&g_file) != 0 || std::strcmp(g_log, wanted)) { std::printf("%s\n", g_log); return false; }
    for (unsigned i = 0; i < sizeof g_file; ++i) if (((unsigned char*)&g_file)[i]) return false;
    for (int k = 0; k < 16; ++k) if (g_all.After[k] != 0x55) return false;                                   // nothing behind the structure is touched
    return true;
}
static bool RowObject()
{
    g_len = 0; g_log[0] = 0;
    return sizeof(File) == 0x2c0 && ov_clear(0) == 0 && g_len == 0
        && Run(3, true, 15, "b250 d1e0 s78 i0 c0 i20 c10 i40 c20 F0 G0 t1 t3 t2 t0 y18 ")
        && Run(0, true, 5, "b250 d1e0 s78 t2 t0 y18 ") && Run(1, false, 10, "b250 d1e0 s78 t1 t3 y18 ") && Run(1, true, 0, "b250 d1e0 s78 i0 c0 F0 G0 y18 ");
}
}   // namespace row

// ---- the model
namespace model {
#ifdef _MSC_VER
typedef __int64 ogg_int64_t;
#else
typedef long long ogg_int64_t;
#endif
typedef struct { int dummy; } vorbis_block;
typedef struct { int dummy; } vorbis_dsp_state;
typedef struct { int dummy; } ogg_stream_state;
typedef struct { int dummy; } ogg_sync_state;
typedef struct vorbis_info { int version; int channels; long rate; long pad[5]; } vorbis_info;
typedef struct vorbis_comment { char** user_comments; int* comment_lengths; int comments; char* vendor; } vorbis_comment;
typedef struct OggVorbis_File {
    void* datasource; int seekable; ogg_sync_state oy; int links;
    ogg_int64_t* offsets; ogg_int64_t* dataoffsets; long* serialnos; ogg_int64_t* pcmlengths;
    vorbis_info* vi; vorbis_comment* vc;
    ogg_stream_state os; vorbis_dsp_state vd; vorbis_block vb;
} OggVorbis_File;

static int g_block, g_dsp, g_stream, g_info, g_comment, g_sync, g_frees;
static OggVorbis_File* g_vf;
int vorbis_block_clear(vorbis_block* vb) { if (vb == &g_vf->vb) ++g_block; return 0; }
void vorbis_dsp_clear(vorbis_dsp_state* v) { if (v == &g_vf->vd) ++g_dsp; }
int ogg_stream_clear(ogg_stream_state* os) { if (os == &g_vf->os) ++g_stream; return 0; }
void vorbis_info_clear(vorbis_info* vi) { vi->channels = -1; ++g_info; }
void vorbis_comment_clear(vorbis_comment* vc) { vc->comments = -1; ++g_comment; }
int ogg_sync_clear(ogg_sync_state* oy) { if (oy == &g_vf->oy) ++g_sync; return 0; }
static void test_free(void* p) { ++g_frees; std::free(p); }

int ov_clear(OggVorbis_File* vf)
{
    if (vf) {
        vorbis_block_clear(&vf->vb);
        vorbis_dsp_clear(&vf->vd);
        ogg_stream_clear(&vf->os);
        if (vf->vi && vf->links) {
            int i;
            for (i = 0; i < vf->links; i++) {
                vorbis_info_clear(vf->vi + i);
                vorbis_comment_clear(vf->vc + i);
            }
            test_free(vf->vi);
            test_free(vf->vc);
        }
        if (vf->dataoffsets) test_free(vf->dataoffsets);
        if (vf->pcmlengths) test_free(vf->pcmlengths);
        if (vf->serialnos) test_free(vf->serialnos);
        if (vf->offsets) test_free(vf->offsets);
        ogg_sync_clear(&vf->oy);
        std::memset(vf, 0, sizeof(*vf));
    }
    return 0;
}

static int Model()
{
    OggVorbis_File vf;
    std::memset(&vf, 0x11, sizeof(vf));
    g_vf = &vf;
    vf.links = 3;
    vf.vi = (vorbis_info*)std::calloc(3, sizeof(vorbis_info));
    vf.vc = (vorbis_comment*)std::calloc(3, sizeof(vorbis_comment));
    vf.offsets = (ogg_int64_t*)std::malloc(32);
    vf.dataoffsets = 0;
    vf.serialnos = (long*)std::malloc(16);
    vf.pcmlengths = (ogg_int64_t*)std::malloc(64);
    int ok = ov_clear(&vf) == 0 && g_block == 1 && g_dsp == 1 && g_stream == 1 && g_info == 3 && g_comment == 3
        && g_sync == 1 && g_frees == 5 && vf.links == 0 && vf.vi == 0 && vf.datasource == 0;
    OggVorbis_File empty;
    std::memset(&empty, 0, sizeof(empty));
    g_vf = &empty;
    ok = ok && ov_clear(&empty) == 0 && g_info == 3 && g_frees == 5 && g_sync == 2;
    ok = ok && ov_clear(0) == 0 && g_block == 2;
    if (!ok) { std::printf("00c8a7e0_TEST FAIL\n"); return 1; }
    std::printf("00c8a7e0_TEST PASS\n");
    return 0;
}
}   // namespace model
int main()
{
    if (!row::RowObject()) { std::printf("00c8a7e0_TEST FAIL (object)\n"); return 1; }
    return model::Model();
}
