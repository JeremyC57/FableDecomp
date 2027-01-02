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
