// Behaviour test for 0x00C8AAF0 ov_time_total (vorbisfile): copy of the model and the logic.
#include <cstdio>
#include <cstdlib>
#pragma comment(linker,"/alternatename:?GetSize@PKCBufferedReader@@QAEKXZ=_not_called")
#pragma comment(linker,"/alternatename:?ReadBlock@PKCBufferedReader@@QAE_NPAXK@Z=_not_called")
#pragma comment(linker,"/alternatename:?Seek@PKCBufferedReader@@QAE_NJW4ESeekOrigin@@@Z=_not_called")
#pragma comment(linker,"/alternatename:?Tell@PKCBufferedReader@@QAEKXZ=_not_called")
#pragma comment(linker,"/alternatename:@_analysis_output_always@32=_not_called")
#pragma comment(linker,"/alternatename:@host_is_big_endian@0=_not_called")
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
#pragma comment(linker,"/alternatename:@ogg_sync_init@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_pageseek@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_reset@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_wrote@8=_not_called")
#pragma comment(linker,"/alternatename:@ov_clear@4=_not_called")
#pragma comment(linker,"/alternatename:@ov_halfrate_p@4=_not_called")
#pragma comment(linker,"/alternatename:@ov_pcm_total@8=_not_called")
#pragma comment(linker,"/alternatename:@ov_time_seek_page@12=_not_called")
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
#pragma comment(linker,"/alternatename:@vorbis_synthesis_headerin@12=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_init@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_lapout@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_pcmout@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_read@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_restart@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_trackonly@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_window@8=_not_called")
extern "C" void not_called() { std::printf("unexpected call\n"); std::exit(9); }
extern "C" { static int* __cdecl ErrnoPlace() { return 0; } int* (__cdecl* _imp___errno)(void) = ErrnoPlace; }
#ifdef _MSC_VER
typedef __int64 ogg_int64_t;
#else
typedef long long ogg_int64_t;
#endif
struct vorbis_info { int version; int channels; long rate; long bu, bn, bl, bw; void* codec_setup; };
struct OggVorbis_File {      // the real places (libpk's fork of libvorbis 1.0.1)
    void* datasource; int seekable; ogg_int64_t offset, end; unsigned char oy[0x1c]; int links; ogg_int64_t* offsets; ogg_int64_t* dataoffsets; long* serialnos; ogg_int64_t* pcmlengths;
    vorbis_info* vi; struct vorbis_comment* vc; ogg_int64_t pcm_offset; int ready_state; long current_serialno; int current_link; double bittrack, samptrack; unsigned char rest[0x400];
};
#define OV_EINVAL -131
#define OPENED 2
extern "C" double __fastcall ov_time_total(OggVorbis_File* vf, int i);          // the row's own object
static int near_(double a, double b) { double d = a - b; return d < 1e-9 && d > -1e-9; }
int main()
{
    ogg_int64_t pcm[4] = { 0, 44100, 0, 11025 };
    vorbis_info vi[2]; vi[0].rate = 44100; vi[1].rate = 22050;
    OggVorbis_File vf; vf.datasource = 0; vf.seekable = 1; vf.links = 2; vf.pcmlengths = pcm; vf.vi = vi; vf.ready_state = 2;
    int ok = 1;
    ok &= near_(ov_time_total(&vf, 0), 1.0);
    ok &= near_(ov_time_total(&vf, 1), 0.5);
    ok &= near_(ov_time_total(&vf, -1), 1.5);
    ok &= near_(ov_time_total(&vf, 2), -131.0);
    vf.seekable = 0; ok &= near_(ov_time_total(&vf, 0), -131.0); vf.seekable = 1;
    vf.ready_state = 1; ok &= near_(ov_time_total(&vf, -1), -131.0);
    if (!ok) { std::printf("00c8aaf0_TEST FAIL\n"); return 1; }
    std::printf("00c8aaf0_TEST PASS\n");
    return 0;
}