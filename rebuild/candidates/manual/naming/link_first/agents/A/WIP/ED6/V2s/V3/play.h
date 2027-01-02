// ---- The row's own object (the whole of vorbisfile.c). The functions of libogg and the rest of libvorbis play a script here:
// 'a' an audio packet of three samples, 'h' a hole, '.' the page is used up.
namespace row {
typedef __int64 int64;
struct Info { int Version, Channels; long Rate, Upper, Nominal, Lower, Window; void* Setup; };
struct Dsp { int Analysis; Info* Vi; float** Pcm; float** PcmRet; int Numbers[9]; int64 Places[6]; void* Backend; };
struct File { void* Source; int Seekable; int64 Offset, End; unsigned char Sync[0x1c]; int Links; int64* Offsets; int64* DataOffsets; long* Serials; int64* Lengths;
    Info* Vi; void* Vc; int64 PcmOffset; int State; long Serial; int Link; double Bits, Samples; unsigned char Stream[0x168]; Dsp Vd; unsigned char Block[0x100]; };
struct Page { unsigned char* Header; long HeaderLength; unsigned char* Body; long BodyLength; };
struct Packet { unsigned char* Bytes; long Length, First, Last; int64 Granule, Number; };
enum { OV_EOF = -2, OV_EINVAL = -131, OV_EBADLINK = -137 };
enum { OPEN = 2, STREAM = 3, READY = 4, SYNC_AT = 0x18, STREAM_AT = 0x78, DSP_AT = 0x1e0 };
struct Play { File F; Info I; const char* Script; int Pages, Inits, Ins, Restarts; long PageSerial, Serials[1]; int64 Lengths[2]; int Waiting, At; float Base; int LapCount; float Lap[2][16]; float* LapPcm[2]; float* Pcm[2]; float Data[2][64]; float Window[16]; int Block, Half, NextBlock; };
static Play* g_play[2]; static const char* g_work; static int g_wrong, g_shown, g_order; static File* g_seekFile; static double g_seekTo; static int g_seekResult;
static Play* Of(void* part, int at) { for (int i = 0; i < 2; ++i) if (g_play[i] && (unsigned char*)&g_play[i]->F + at == (unsigned char*)part) return g_play[i]; return 0; }
static Play& Dec(void* vd) { Play* p = Of(vd, DSP_AT); if (!p) { ++g_wrong; p = g_play[0]; } return *p; }
static void Set(Play& p, int state, const char* script, int pages, float base, int block, float window)
{
    std::memset(&p, 0, sizeof p); p.Script = script; p.Pages = pages; p.Base = base; p.Block = block; p.PageSerial = p.Serials[0] = 7; p.LapCount = 16;
    p.F.Seekable = 1; p.F.End = 1000; p.F.Links = 1; p.F.Serials = p.Serials; p.F.Lengths = p.Lengths; p.F.Vi = &p.I; p.F.State = state; p.F.Serial = 7; p.I.Channels = 2; p.I.Setup = &p;
    p.Lengths[0] = 20; p.Lengths[1] = 500;
    for (int c = 0; c < 2; ++c) { for (int i = 0; i < 64; ++i) p.Data[c][i] = base + 100.0f * c + i; for (int j = 0; j < 16; ++j) { p.Lap[c][j] = 1000.0f * (c + 1) + j; p.Window[j] = window; } p.LapPcm[c] = p.Lap[c]; }
}
}
extern "C" {
using namespace row;
int __fastcall ogg_stream_packetout(void* os, Packet* op)
{
    Play* p = Of(os, STREAM_AT); const char*& s = p ? p->Script : g_work; char c = *s; if (c) ++s;
    if (op) { op->Length = 5; op->Last = 0; op->Granule = c == 'g' ? 90 : -1; }
    return c == 'h' ? -1 : c == 'a' || c == 'g' ? 1 : 0;
}
long __fastcall ogg_sync_pageseek(void* oy, Page* og)
{
    Play* p = Of(oy, SYNC_AT); if (!p) { ++g_wrong; return 0; }
    if (!p->Pages) return 0;
    --p->Pages; og->Header = (unsigned char*)&p->PageSerial; og->HeaderLength = 27; og->Body = 0; og->BodyLength = 0; return 10;
}
int __fastcall ogg_page_serialno(Page* og) { return *(long*)og->Header; }
int __fastcall ogg_page_eos(Page*) { return 0; }
int __fastcall ogg_stream_reset_serialno(void*, int serial) { if (serial != 7) ++g_wrong; return 0; }
int __fastcall ogg_stream_pagein(void* os, Page*) { Play* p = Of(os, STREAM_AT); if (p) ++p->Ins; return 0; }
int __fastcall ogg_stream_init(void*, int) { return 0; }
int __fastcall ogg_stream_reset(void*) { return 0; }
int __fastcall ogg_stream_clear(void*) { return 0; }
int __fastcall vorbis_synthesis_restart(Dsp* v) { Play& p = Dec(v); ++p.Restarts; p.Waiting = 0; return 0; }
int __fastcall vorbis_synthesis_init(Dsp* v, Info* vi) { Play& p = Dec(v); ++p.Inits; if (vi != &p.I) ++g_wrong; return 0; }
int __fastcall vorbis_block_init(Dsp*, void*) { return 0; }
int __fastcall vorbis_block_clear(void*) { return 0; }
void __fastcall vorbis_dsp_clear(Dsp*) { }
int __fastcall vorbis_synthesis(void*, Packet*) { return 0; }
int __fastcall vorbis_synthesis_blockin(Dsp* v, void*) { Dec(v).Waiting += 3; return 0; }
int __fastcall vorbis_synthesis_pcmout(Dsp* v, float*** pcm) { Play& p = Dec(v); if (pcm) { p.Pcm[0] = p.Data[0] + p.At; p.Pcm[1] = p.Data[1] + p.At; *pcm = p.Pcm; } return p.Waiting; }
int __fastcall vorbis_synthesis_read(Dsp* v, int n) { Play& p = Dec(v); p.Waiting -= n; p.At += n; return 0; }
int __fastcall vorbis_synthesis_lapout(Dsp* v, float*** pcm) { Play& p = Dec(v); *pcm = p.LapPcm; return p.LapCount; }
long __fastcall vorbis_packet_blocksize(Info*, Packet*) { return 8; }
int __fastcall vorbis_info_blocksize(Info* vi, int zo) { if (zo) ++g_wrong; Play* p = (Play*)vi->Setup; int n = p->Block; if (p->NextBlock) p->Block = p->NextBlock; return n; }
float* __fastcall vorbis_window(Dsp* v, int w) { if (w) ++g_wrong; return Dec(v).Window; }
int __fastcall ov_halfrate_p(File* f) { return ((Play*)f->Vi->Setup)->Half; }
int64 __fastcall ov_pcm_total(File*, int) { return 480; }
void __fastcall _analysis_output_always(char* name, int i, float* v, int n, int bark, int dB, int64 off)
{ ++g_shown; if (i || bark || dB || off || std::strncmp(name, "pcm", 3) || v[0] != (name[3] == 'L' ? 1000.0f : 2000.0f)) ++g_wrong; g_order = g_order * 100 + n; }
int __fastcall ov_time_seek_page(File* f, double seconds) { g_seekFile = f; g_seekTo = seconds; Play* p = (Play*)f->Vi->Setup; p->Waiting = 0; return g_seekResult; }
static int g_errno; static int* __cdecl ErrnoPlace() { return &g_errno; }
int* (__cdecl* _imp___errno)(void) = ErrnoPlace;                                                // the import of errno
void not_called() { std::printf("unexpected call\n"); std::exit(9); }
int __fastcall ov_crosslap(File* a, File* b);
int __fastcall ov_raw_seek_lap(File* f, int64 pos);
int __fastcall ov_time_seek_page_lap(File* f, double seconds);
}
namespace row {
// n samples of both channels: the first `mixed` are old * ww + new * (1 - ww), the rest untouched
static bool Spliced(Play& out, Play& in, int from, int mixed, float ww)
{
    for (int c = 0; c < 2; ++c) for (int i = 0; i < 16; ++i) {
        float was = 1000.0f * (c + 1) + i, lap = in.Base + 100.0f * c + from + i;
        if (out.Lap[c][i] != (i < mixed ? was * ww + lap * (1.0f - ww) : was)) return false;
    }
    return !g_wrong;
}
