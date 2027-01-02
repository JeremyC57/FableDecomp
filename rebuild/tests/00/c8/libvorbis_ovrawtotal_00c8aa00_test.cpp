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
// ov_raw_total: per-link byte span offsets[i+1]-offsets[i]; i<0 sums every link; OV_EINVAL guards.
#ifdef _MSC_VER
typedef __int64 i64;
#else
typedef long long i64;
#endif
struct vorbis_info;
struct OggVorbis_File {      // the real places (libpk's fork of libvorbis 1.0.1)
    void* datasource; int seekable; __int64 offset, end; unsigned char oy[0x1c]; int links; __int64* offsets; __int64* dataoffsets; long* serialnos; __int64* pcmlengths;
    vorbis_info* vi; struct vorbis_comment* vc; __int64 pcm_offset; int ready_state; long current_serialno; int current_link; double bittrack, samptrack; unsigned char rest[0x400];
};
typedef OggVorbis_File VF;
extern "C" i64 __fastcall ov_raw_total(VF* vf, int i);          // the row's own object
int main()
{
    i64 big = (i64)5000000 * 1000;
    i64 off[4] = { 0, 1000, big, big + 123 };
    VF vf; vf.seekable = 1; vf.links = 3; vf.offsets = off; vf.ready_state = 2;
    if (ov_raw_total(&vf, 1) != big - 1000 || ov_raw_total(&vf, -1) != big + 123) { std::printf("00c8aa00_TEST FAIL\n"); return 1; }
    if (ov_raw_total(&vf, 3) != -131) { std::printf("00c8aa00_TEST FAIL\n"); return 1; }
    vf.ready_state = 1;
    if (ov_raw_total(&vf, 0) != -131) { std::printf("00c8aa00_TEST FAIL\n"); return 1; }
    vf.ready_state = 4; vf.seekable = 0;
    if (ov_raw_total(&vf, 0) != -131) { std::printf("00c8aa00_TEST FAIL\n"); return 1; }
    std::printf("00c8aa00_TEST PASS\n");
    return 0;
}