// Behaviour test for 0x00C8BAE0 ov_comment (vorbisfile): copy of the model and the logic.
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
struct vorbis_info { int version; int channels; long rate; long bu, bn, bl, bw; void* codec_setup; };
struct vorbis_comment { char** user_comments; int* comment_lengths; int comments; char* vendor; };
struct OggVorbis_File {      // the real places (libpk's fork of libvorbis 1.0.1)
    void* datasource; int seekable; __int64 offset, end; unsigned char oy[0x1c]; int links; __int64* offsets; __int64* dataoffsets; long* serialnos; __int64* pcmlengths;
    vorbis_info* vi; struct vorbis_comment* vc; __int64 pcm_offset; int ready_state; long current_serialno; int current_link; double bittrack, samptrack; unsigned char rest[0x400];
};
#define STREAMSET 3
extern "C" vorbis_comment* __fastcall ov_comment(OggVorbis_File* vf, int link);          // the row's own object
int main()
{
    vorbis_info vi[3]; vorbis_comment vc[3];
    OggVorbis_File vf; vf.datasource = 0; vf.seekable = 1; vf.links = 3; vf.vi = vi; vf.vc = vc; vf.ready_state = 4; vf.current_link = 2;
    int ok = 1;
    ok &= ov_comment(&vf, 1) == &vf.vc[1];
    ok &= ov_comment(&vf, 3) == 0;
    ok &= ov_comment(&vf, -1) == &vf.vc[2];
    vf.ready_state = 2; ok &= ov_comment(&vf, -1) == &vf.vc[0];
    vf.seekable = 0; ok &= ov_comment(&vf, 2) == &vf.vc[0];
    if (!ok) { std::printf("00c8bae0_TEST FAIL\n"); return 1; }
    std::printf("00c8bae0_TEST PASS\n");
    return 0;
}