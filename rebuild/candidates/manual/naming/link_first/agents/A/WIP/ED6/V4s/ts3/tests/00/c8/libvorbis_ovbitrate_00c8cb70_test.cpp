// Behaviour test for libvorbis vorbisfile.c ov_bitrate (retail 0x00C8CB70): a copy over a model OggVorbis_File with two
// links -- OV_EINVAL before OPENED and past the last link, the whole-file bitrate (bits of every link over the total time,
// rounded), one seekable link's bitrate, and the unseekable answers (link 0 for any i; nominal, (upper+lower)/2, upper, OV_FALSE).
#include <cstdio>
#include <cstring>
#include <cmath>
#include <cstdlib>
// the object is the whole of vorbisfile.c: what the row never calls ends the test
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
#pragma comment(linker,"/alternatename:@ogg_stream_clear@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_init@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_packetout@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_packetpeek@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_pagein@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_reset@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_reset_serialno@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_buffer@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_clear@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_init@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_pageseek@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_reset@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_wrote@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_block_clear@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_block_init@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_comment_clear@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_comment_init@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_dsp_clear@4=_not_called")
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
#pragma comment(linker,"/alternatename:@vorbis_synthesis_restart@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_trackonly@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_window@8=_not_called")
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
extern "C" { static int* __cdecl ErrnoPlace() { return 0; } int* (__cdecl* _imp___errno)(void) = ErrnoPlace; double (__cdecl* _imp__floor)(double) = std::floor; }   // the imports
#ifdef _MSC_VER
typedef __int64 ogg_int64_t;
#else
typedef long long ogg_int64_t;
#endif
typedef struct vorbis_info { int version; int channels; long rate; long bitrate_upper; long bitrate_nominal; long bitrate_lower; long bitrate_window; void *codec_setup; } vorbis_info;
struct OggVorbis_File {      // the real places (libpk's fork of libvorbis 1.0.1)
    void* datasource; int seekable; __int64 offset, end; unsigned char oy[0x1c]; int links; __int64* offsets; __int64* dataoffsets; long* serialnos; __int64* pcmlengths;
    vorbis_info* vi; struct vorbis_comment* vc; __int64 pcm_offset; int ready_state; long current_serialno; int current_link; double bittrack, samptrack; unsigned char rest[0x400];
};
#define OV_FALSE  -1
#define OV_EINVAL -131
#define OPENED 2
extern "C" long __fastcall ov_bitrate(OggVorbis_File* vf, int i);          // the row's own object
static int fail(const char* w){ std::printf("%s\n00c8cb70_TEST FAIL\n", w); return 1; }

int main()
{
    OggVorbis_File vf; vorbis_info vi[2];
    ogg_int64_t offsets[3] = { 0, 100000, 400000 }, dataoffsets[2] = { 4000, 110000 }, pcmlengths[4] = { 0, 44100 * 10, 0, 44100 * 5 };
    std::memset(&vf, 0, sizeof(vf)); std::memset(vi, 0, sizeof(vi));
    vi[0].rate = 44100; vi[1].rate = 44100;
    vf.links = 2; vf.offsets = offsets; vf.dataoffsets = dataoffsets; vf.pcmlengths = pcmlengths; vf.vi = vi; vf.seekable = 1;
    vf.ready_state = 1;
    if (ov_bitrate(&vf, 0) != OV_EINVAL) return fail("not opened");
    vf.ready_state = OPENED;
    if (ov_bitrate(&vf, 2) != OV_EINVAL) return fail("past last link");
    /* link 0: 96000 bytes in 10 s = 76800 bps; link 1: 290000 bytes in 5 s = 464000 bps; whole: 386000*8/15 = 205866.67 -> 205867 */
    if (ov_bitrate(&vf, 0) != 76800) return fail("link 0");
    if (ov_bitrate(&vf, 1) != 464000) return fail("link 1");
    if (ov_bitrate(&vf, -1) != 205867) return fail("whole file");
    /* a link that starts behind 8 GB: 30000 bytes in 7 s = 34285.71 bps -> 34286 */
    ogg_int64_t far_[2] = { ((ogg_int64_t)1 << 33) + 5, ((ogg_int64_t)1 << 33) + 30005 }, farData[1] = { ((ogg_int64_t)1 << 33) + 5 }, farLengths[2] = { 0, 44100 * 7 };
    vf.links = 1; vf.offsets = far_; vf.dataoffsets = farData; vf.pcmlengths = farLengths;
    if (ov_bitrate(&vf, 0) != 34286 || ov_bitrate(&vf, -1) != 34286) return fail("behind 8 GB");
    vf.links = 2; vf.offsets = offsets; vf.dataoffsets = dataoffsets; vf.pcmlengths = pcmlengths;
    /* unseekable: link 0 answers for every i, from the header hints */
    vf.seekable = 0;
    vi[0].bitrate_nominal = 128000;
    if (ov_bitrate(&vf, 1) != 128000 || ov_bitrate(&vf, 0) != 128000) return fail("nominal");
    vi[0].bitrate_nominal = 0; vi[0].bitrate_upper = 160000; vi[0].bitrate_lower = 96000;
    if (ov_bitrate(&vf, 0) != 128000) return fail("mean");
    vi[0].bitrate_lower = 0;
    if (ov_bitrate(&vf, 0) != 160000) return fail("upper");
    vi[0].bitrate_upper = 0;
    if (ov_bitrate(&vf, 0) != OV_FALSE) return fail("false");
    std::printf("00c8cb70_TEST PASS\n");
    return 0;
}