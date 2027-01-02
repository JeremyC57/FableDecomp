// Behaviour test for 0x00C8B9D0 ov_time_tell (vorbisfile): copy of the model and the logic, with stand-in callees.
#include <cstdio>
#include <cstdlib>
#include <cmath>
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
struct vorbis_info { int version; int channels; long rate; long bu, bn, bl, bw; void* codec_setup; };
struct OggVorbis_File {      // the real places (libpk's fork of libvorbis 1.0.1)
    void* datasource; int seekable; __int64 offset, end; unsigned char oy[0x1c]; int links; __int64* offsets; __int64* dataoffsets; long* serialnos; __int64* pcmlengths;
    vorbis_info* vi; struct vorbis_comment* vc; __int64 pcm_offset; int ready_state; long current_serialno; int current_link; double bittrack, samptrack; unsigned char rest[0x400];
};
#define OV_EINVAL -131
#define OPENED 2
extern "C" double __fastcall ov_time_tell(OggVorbis_File* vf);          // the row's own object
static int near_(double a, double b) { double d = a - b; return d < 1e-9 && d > -1e-9; }
int main()
{
    ogg_int64_t pcm[4] = { 0, 44100, 0, 22050 };
    vorbis_info vi[2]; vi[0].rate = 44100; vi[1].rate = 22050;
    OggVorbis_File vf; vf.datasource = 0; vf.seekable = 1; vf.links = 2; vf.pcmlengths = pcm; vf.vi = vi; vf.ready_state = 4;
    int ok = 1;
    vf.pcm_offset = 50000;                                        // inside link 1: 1 s + 5900 / 22050
    ok &= near_(ov_time_tell(&vf), 1.0 + 5900.0 / 22050.0);
    vf.pcm_offset = 22050;                                        // inside link 0: 0.5 s
    ok &= near_(ov_time_tell(&vf), 0.5);
    vf.ready_state = 2;
    ogg_int64_t pcm3[6] = { 0, 2000, 0, 2000, 0, 2000 }; vorbis_info vi3[3]; vi3[0].rate = 1000; vi3[1].rate = 2000; vi3[2].rate = 500;
    OggVorbis_File three = vf; three.links = 3; three.pcmlengths = pcm3; three.vi = vi3;      // three links with a rate each: the loop has to go on to the right one
    three.pcm_offset = 1500; ok &= near_(ov_time_tell(&three), 1.5);
    three.pcm_offset = 3000; ok &= near_(ov_time_tell(&three), 2.5);
    three.pcm_offset = 5000; ok &= near_(ov_time_tell(&three), 5.0);
    vf.seekable = 0; vf.pcm_offset = 4410;                        // unseekable: link 0 rate
    ok &= near_(ov_time_tell(&vf), 0.1);
    vf.ready_state = 1; ok &= near_(ov_time_tell(&vf), -131.0);
    if (!ok) { std::printf("00c8b9d0_TEST FAIL\n"); return 1; }
    std::printf("00c8b9d0_TEST PASS\n");
    return 0;
}