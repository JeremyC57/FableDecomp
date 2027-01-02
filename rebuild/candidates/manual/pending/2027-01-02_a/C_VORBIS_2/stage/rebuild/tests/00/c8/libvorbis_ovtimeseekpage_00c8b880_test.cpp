// Behaviour test for ov_time_seek_page (0x00c8b880): vorbisfile time -> pcm translation over a three-link file.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cmath>
#pragma comment(linker,"/alternatename:?GetSize@PKCBufferedReader@@QAEKXZ=_not_called")
#pragma comment(linker,"/alternatename:?ReadBlock@PKCBufferedReader@@QAE_NPAXK@Z=_not_called")
#pragma comment(linker,"/alternatename:?Tell@PKCBufferedReader@@QAEKXZ=_not_called")
#pragma comment(linker,"/alternatename:@__security_check_cookie@4=_not_called")
#pragma comment(linker,"/alternatename:@_analysis_output_always@32=_not_called")
#pragma comment(linker,"/alternatename:@ogg_page_continued@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_page_eos@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_clear@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_init@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_packetout@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_reset@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_buffer@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_clear@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_init@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_wrote@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_block_init@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_comment_clear@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_comment_init@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_info_blocksize@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_info_clear@4=_not_called")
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
#pragma comment(linker,"/alternatename:@vorbis_synthesis_trackonly@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_window@8=_not_called")
#define FABLE_RETAIL_PKCBUFFEREDREADER_POLL_PASS23
#define FABLE_RETAIL_PKCBUFFEREDREADER_STREAM
#include "libpk/PKCBufferedReader.h"
// ---- The row's own object (the whole of vorbisfile.c, so ov_pcm_seek_page 0x00C8AE90 is the real one). The stream is played here: three links, and every byte
// of it is a page that ends one sample further. The page it stops at then shows the exact sample that was asked for: pcm_offset is the sample before it.
namespace row {
struct Info { int Version, Channels; long Rate; int Gap[5]; };
struct File { void* Source; int Seekable; __int64 Offset, End; unsigned char Sync[0x1c]; int Links; __int64* Offsets; __int64* DataOffsets; long* Serials; __int64* Lengths;
    Info* Vi; void* Vc; __int64 PcmOffset; int State; long Serial; int Link; double Bits, Samples; unsigned char Stream[0x168]; unsigned char Rest[0xe0]; };
struct Page { unsigned char* Header; long HeaderLength; unsigned char* Body; long BodyLength; };
struct Packet { unsigned char* Bytes; long Length, First, Last; __int64 Granule, Number; };
static __int64 g_offsets[4] = { 50, 2050, 4050, 6050 }, g_lengths[6] = { 0, 2000, 300, 2000, 70, 2000 }, g_in; static long g_serials[3] = { 11, 12, 13 }; static File g_file; static Info g_info[3]; static int g_wrong;
static int LinkAt(__int64 at) { return at < 2050 ? 0 : at < 4050 ? 1 : 2; }
static __int64 Granule(__int64 at) { int l = LinkAt(at); return g_lengths[l * 2] + at - g_offsets[l] + 1; }
}
bool PKCBufferedReader::Seek(long offset, ESeekOrigin origin) { if (origin != SEEK_ORIGIN_START || offset < 50 || offset >= 6050 || this != row::g_file.Source) ++row::g_wrong; return true; }
extern "C" {
using namespace row;
int __fastcall ogg_sync_reset(void*) { return 0; }
long __fastcall ogg_sync_pageseek(void*, Page* og) { if (g_file.Offset < 50 || g_file.Offset >= 6050) { ++g_wrong; return 0; } og->Header = (unsigned char*)(unsigned long)g_file.Offset; og->HeaderLength = 1; og->Body = 0; og->BodyLength = 0; return 1; }
__int64 __fastcall ogg_page_granulepos(Page* og) { return Granule((unsigned long)og->Header); }
int __fastcall ogg_page_serialno(Page* og) { return g_serials[LinkAt((unsigned long)og->Header)]; }
int __fastcall ogg_stream_reset_serialno(void*, int serial) { if (serial != g_serials[g_file.Link]) ++g_wrong; return 0; }
int __fastcall ogg_stream_pagein(void*, Page* og) { g_in = Granule((unsigned long)og->Header); return 0; }
int __fastcall ogg_stream_packetpeek(void*, Packet* op) { op->Granule = g_in; return 1; }
int __fastcall vorbis_synthesis_restart(void*) { return 0; }
void __fastcall vorbis_dsp_clear(void*) { }
int __fastcall vorbis_block_clear(void*) { return 0; }
static int* __cdecl ErrnoPlace() { return 0; } int* (__cdecl* _imp___errno)(void) = ErrnoPlace; double (__cdecl* _imp__floor)(double) = std::floor;                 // the import of errno
void not_called() { std::printf("unexpected call\n"); std::exit(9); }
int __fastcall ov_time_seek_page(row::File* vf, double seconds);
}
namespace row {
static bool Run(int link, int seekable, int state, double seconds, int wanted, int sample)
{
    static int source; std::memset(&g_file, 0, sizeof g_file); g_file.Source = &source; g_file.Seekable = seekable; g_file.End = 6050; g_file.Links = 3; g_file.Offsets = g_offsets; g_file.Serials = g_serials; g_file.Lengths = g_lengths;
    g_file.Vi = g_info; g_file.State = state; g_file.Link = link; g_file.Serial = g_serials[link]; g_file.PcmOffset = -7; g_info[0].Rate = 1000; g_info[1].Rate = 2000; g_info[2].Rate = 500;
    int r = ov_time_seek_page(&g_file, seconds);
    return r == wanted && !g_wrong && g_file.PcmOffset == (wanted ? -7 : sample - 1) && g_file.Link == (wanted ? link : sample / 2000);
}
static bool RowObject()                                  // 2 s of 1000 a second, 1 s of 2000, 4 s of 500
{
    return Run(0, 1, 4, 1.5, 0, 1500) && Run(0, 1, 4, 2.5, 0, 3000) && Run(1, 1, 2, 2.00126, 0, 2002) && Run(1, 1, 4, 5.0, 0, 5000) && Run(2, 1, 4, 6.9999, 0, 5999) && Run(2, 1, 4, 0.0025, 0, 2)
        && Run(1, 1, 4, -0.001, -131, 0) && Run(1, 1, 4, 7.001, -131, 0) && Run(1, 0, 4, 1.0, -138, 0) && Run(1, 1, 1, 1.0, -131, 0);
}
}   // namespace row

// ---- the model
namespace model {
#ifdef _MSC_VER
typedef __int64 ogg_int64_t;
#else
typedef long long ogg_int64_t;
#endif
struct vorbis_info { int version; int channels; long rate; };
struct OggVorbis_File {
    int seekable; int links; ogg_int64_t* pcmlengths; vorbis_info* vi; int ready_state;
};
#define OV_EINVAL  -131
#define OV_ENOSEEK -138
#define OPENED     2
static ogg_int64_t g_target = -1;
static ogg_int64_t ov_pcm_total(OggVorbis_File* vf, int i)
{
    if (vf->ready_state < OPENED) return OV_EINVAL;
    if (!vf->seekable || i >= vf->links) return OV_EINVAL;
    if (i < 0) { ogg_int64_t acc = 0; for (int k = 0; k < vf->links; k++) acc += ov_pcm_total(vf, k); return acc; }
    return vf->pcmlengths[i * 2 + 1];
}
static double ov_time_total(OggVorbis_File* vf, int i)
{
    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (!vf->seekable || i >= vf->links) return (OV_EINVAL);
    if (i < 0) { double acc = 0; for (int k = 0; k < vf->links; k++) acc += ov_time_total(vf, k); return acc; }
    return ((double)(vf->pcmlengths[i * 2 + 1]) / vf->vi[i].rate);
}
static int ov_pcm_seek_page(OggVorbis_File*, ogg_int64_t pos) { g_target = pos; return 0; }
static int ov_time_seek_page(OggVorbis_File* vf, double seconds)
{
    int link = -1;
    ogg_int64_t pcm_total = ov_pcm_total(vf, -1);
    double time_total = ov_time_total(vf, -1);
    if (vf->ready_state < OPENED) return (OV_EINVAL);
    if (!vf->seekable) return (OV_ENOSEEK);
    if (seconds < 0 || seconds > time_total) return (OV_EINVAL);
    for (link = vf->links - 1; link >= 0; link--) {
        pcm_total -= vf->pcmlengths[link * 2 + 1];
        time_total -= ov_time_total(vf, link);
        if (seconds >= time_total) break;
    }
    {
        ogg_int64_t target = pcm_total + (ogg_int64_t)((seconds - time_total) * vf->vi[link].rate);
        return (ov_pcm_seek_page(vf, target));
    }
}
static int Model()
{
    // links: 2 s at 1000 Hz, 1 s at 2000 Hz, 4 s at 500 Hz -> pcm 2000, 2000, 2000; total 7 s, 6000 samples
    ogg_int64_t pl[6] = { 0, 2000, 0, 2000, 0, 2000 };
    vorbis_info vi[3]; vi[0].rate = 1000; vi[1].rate = 2000; vi[2].rate = 500;
    OggVorbis_File vf; vf.seekable = 1; vf.links = 3; vf.pcmlengths = pl; vf.vi = vi; vf.ready_state = OPENED;
    int bad = 0;
    if (ov_time_seek_page(&vf, 1.5) != 0 || g_target != 1500) bad = 1;            // link 0
    if (ov_time_seek_page(&vf, 2.5) != 0 || g_target != 3000) bad = 2;            // link 1: 2000 + 0.5*2000
    if (ov_time_seek_page(&vf, 5.0) != 0 || g_target != 5000) bad = 3;            // link 2: 4000 + 2*500
    if (ov_time_seek_page(&vf, -1.0) != OV_EINVAL) bad = 4;
    if (ov_time_seek_page(&vf, 7.5) != OV_EINVAL) bad = 5;
    vf.seekable = 0;
    if (ov_time_seek_page(&vf, 1.0) != OV_ENOSEEK) bad = 6;
    vf.seekable = 1; vf.ready_state = 1;
    if (ov_time_seek_page(&vf, 1.0) != OV_EINVAL) bad = 7;
    if (bad) { std::printf("00c8b880_TEST FAIL\n"); return 1; }
    std::printf("00c8b880_TEST PASS\n");
    return 0;
}
}   // namespace model
int main()
{
    if (!row::RowObject()) { std::printf("00c8b880_TEST FAIL (object)\n"); return 1; }
    return model::Model();
}
