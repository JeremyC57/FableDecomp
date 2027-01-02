// Behaviour test for libvorbis ov_crosslap 0x00C8C3E0 (vorbisfile.c): degenerate / not-open cases, init errors, then a
// cross-lap: vf1's lapping data (stand-in _ov_getlap) spliced into vf2's lap-out buffer with the shorter window squared.
#include <cstdio>
#include <cmath>
#include <cstdlib>
#include <cstring>
#pragma comment(linker,"/alternatename:@ogg_sync_clear@4=_not_called")
#pragma comment(linker,"/alternatename:?GetSize@PKCBufferedReader@@QAEKXZ=_not_called")
#pragma comment(linker,"/alternatename:?ReadBlock@PKCBufferedReader@@QAE_NPAXK@Z=_not_called")
#pragma comment(linker,"/alternatename:?Seek@PKCBufferedReader@@QAE_NJW4ESeekOrigin@@@Z=_not_called")
#pragma comment(linker,"/alternatename:?Tell@PKCBufferedReader@@QAEKXZ=_not_called")
#pragma comment(linker,"/alternatename:@ogg_page_continued@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_page_granulepos@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_stream_packetpeek@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_buffer@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_init@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_reset@4=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_wrote@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_comment_clear@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_comment_init@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_info_clear@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_info_init@4=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_halfrate@8=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_headerin@12=_not_called")
#pragma comment(linker,"/alternatename:@vorbis_synthesis_trackonly@8=_not_called")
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
static Play* g_play[2]; static const char* g_work; static int g_wrong, g_shown, g_order;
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
static int g_resets;
int __fastcall ogg_stream_reset_serialno(void*, int serial) { ++g_resets; if (serial != 7) ++g_wrong; return 0; }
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
// This is the last call before the object takes its blocks from the stack, and the runtime's stack function leaves ecx in the first word of a block. ecx is 0
// here, so a pointer that the object forgets to set in its first block is 0 and the next write through it stops the test.
static int __fastcall Result(int, int half) { return half; }
static int (__fastcall* g_result)(int ecx, int half) = Result;
int __fastcall vorbis_synthesis_halfrate_p(Info* vi) { return g_result(0, ((Play*)vi->Setup)->Half); }
void __fastcall _analysis_output_always(char* name, int i, float* v, int n, int bark, int dB, int64 off)
{ ++g_shown; if (i || bark || dB || off || std::strncmp(name, "pcm", 3) || v[0] != (name[3] == 'L' ? 1000.0f : 2000.0f)) ++g_wrong; g_order = g_order * 100 + n; }
static int g_errno; static int* __cdecl ErrnoPlace() { return &g_errno; }
int* (__cdecl* _imp___errno)(void) = ErrnoPlace; double (__cdecl* _imp__floor)(double) = std::floor;          // the imports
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
static Play a, b;
static int Lap(const char* first, int pages, int block1, int block2, int half2 = 0)
{
    Set(a, OPEN, first, pages, 10.0f, block1, 0.5f); Set(b, READY, "a", 0, 300.0f, block2, 0.25f); b.Half = half2; g_play[0] = &a; g_play[1] = &b; g_wrong = g_shown = g_order = g_resets = 0;
    return ov_crosslap(&a.F, &b.F);
}
static bool RowObject()
{
    Set(a, OPEN, "", 0, 0, 16, 0); Set(b, OPEN - 1, "", 0, 0, 16, 0); g_play[0] = &a; g_play[1] = &b;
    if (ov_crosslap(&a.F, &a.F) != 0 || ov_crosslap(&a.F, &b.F) != OV_EINVAL || ov_crosslap(&b.F, &a.F) != OV_EINVAL) return false;
    // the first file opens its decoder (a hole is passed over), then gives eight samples from three packets on two pages
    if (Lap("haa.a", 2, 16, 8) != 0 || a.F.State != READY || a.Inits != 1 || a.Ins != 2 || g_resets != 1 || a.Waiting != 1 || a.At != 8 || b.Waiting != 3) return false;
    if (!Spliced(b, a, 0, 4, 0.0625f) || g_shown != 2 || g_order != 1616) return false;             // the shorter window, of the second file
    if (Lap("haa.a", 2, 8, 16) != 0 || !Spliced(b, a, 0, 4, 0.25f) || g_order != 808) return false; // the shorter window, of the first file
    if (Lap("haa.a", 2, 16, 8, 1) != 0 || !Spliced(b, a, 0, 2, 0.0625f) || g_order != 1616) return false;    // the second file at half rate
    Lap("h", 1, 16, 8);                                                                             // no packet: the samples come from the last block
    for (int i = 0; i < 4; ++i) if (b.Lap[0][i] != (1000.0f + i) * 0.0625f + (1000.0f + i) * 0.9375f) return false;
    if (Lap("", 0, 16, 8) != OV_EOF || a.F.State != OPEN) return false;                             // no page at all
    Set(a, OPEN, "", 1, 0, 16, 0); a.PageSerial = 8; if (ov_crosslap(&a.F, &b.F) != OV_EBADLINK) return false;      // a page of no known stream
    Set(a, READY, "aaa", 0, 0, 16, 0); Set(b, READY, "h.", 0, 0, 8, 0); if (ov_crosslap(&a.F, &b.F) != OV_EOF || a.At != 0) return false; // the second file ends
    return !g_wrong;
}
}   // namespace row

// ---- the model
namespace model {
#define OV_EINVAL -131
#define OPENED 2
struct vorbis_info { int version; int channels; int blocksize0; };
struct File { int ready_state; int init_err; int prime_err; int halfrate; vorbis_info vi; float window[8]; float* lap[2]; };
static int g_dumps;
static int _ov_initset(File* vf) { return vf->init_err; }
static int _ov_initprime(File* vf) { return vf->prime_err; }
static vorbis_info* ov_info(File* vf, int) { return &vf->vi; }
static int ov_halfrate_p(File* vf) { return vf->halfrate; }
static int vorbis_info_blocksize(vorbis_info* vi, int) { return vi->blocksize0; }
static float* vorbis_window(File* vf, int) { return vf->window; }
static void _ov_getlap(File*, vorbis_info*, File*, float** lappcm, int n) { for (int c = 0; c < 2; ++c) for (int i = 0; i < n; ++i) lappcm[c][i] = 10.0f; }
static void vorbis_synthesis_lapout(File* vf, float*** pcm) { *pcm = vf->lap; }
static void _analysis_output_always(const char*, int, float*, int, int, int, int) { ++g_dumps; }
static void _ov_splice(float** pcm, float** lappcm, int n1, int n2, int ch1, int ch2, float* w1, float* w2)
{
    int i, j; float* w = w1; int n = n1;
    if (n1 > n2) { n = n2; w = w2; }
    for (j = 0; j < ch1 && j < ch2; j++) {
        float* s = lappcm[j]; float* d = pcm[j];
        for (i = 0; i < n; i++) { float wd = w[i] * w[i]; float ws = 1.0f - wd; d[i] = d[i] * wd + s[i] * ws; }
    }
    for (; j < ch2; j++) { float* d = pcm[j]; for (i = 0; i < n; i++) d[i] = d[i] * w[i] * w[i]; }
}
static int ov_crosslap(File* vf1, File* vf2)
{
    if (vf1 == vf2) return 0;
    if (vf1->ready_state < OPENED) return OV_EINVAL;
    if (vf2->ready_state < OPENED) return OV_EINVAL;
    int ret = _ov_initset(vf1); if (ret) return ret;
    ret = _ov_initprime(vf2); if (ret) return ret;
    vorbis_info* vi1 = ov_info(vf1, -1); vorbis_info* vi2 = ov_info(vf2, -1);
    int hs1 = ov_halfrate_p(vf1), hs2 = ov_halfrate_p(vf2);
    float** lappcm = (float**)std::malloc(sizeof(*lappcm) * vi1->channels);
    int n1 = vorbis_info_blocksize(vi1, 0) >> (1 + hs1);
    int n2 = vorbis_info_blocksize(vi2, 0) >> (1 + hs2);
    float* w1 = vorbis_window(vf1, 0); float* w2 = vorbis_window(vf2, 0);
    for (int i = 0; i < vi1->channels; i++) lappcm[i] = (float*)std::malloc(sizeof(**lappcm) * n1);
    _ov_getlap(vf1, vi1, vf1, lappcm, n1);
    float** pcm; vorbis_synthesis_lapout(vf2, &pcm);
    _analysis_output_always("pcmL", 0, pcm[0], n1 * 2, 0, 0, 0);
    _analysis_output_always("pcmR", 0, pcm[1], n1 * 2, 0, 0, 0);
    _ov_splice(pcm, lappcm, n1, n2, vi1->channels, vi2->channels, w1, w2);
    for (int i = 0; i < vi1->channels; i++) std::free(lappcm[i]);
    std::free(lappcm);
    return 0;
}
static int Model()
{
    static float l0[8], l1[8];
    File a, b;
    a.ready_state = 4; a.init_err = 0; a.prime_err = 0; a.halfrate = 0; a.vi.channels = 2; a.vi.blocksize0 = 16;
    b = a; b.vi.blocksize0 = 8; b.lap[0] = l0; b.lap[1] = l1;
    for (int i = 0; i < 8; ++i) { a.window[i] = 1.0f; b.window[i] = 0.5f; l0[i] = 2.0f; l1[i] = 4.0f; }
    bool ok = ov_crosslap(&a, &a) == 0;
    a.ready_state = 1; ok = ok && ov_crosslap(&a, &b) == OV_EINVAL; a.ready_state = 4;
    b.ready_state = 0; ok = ok && ov_crosslap(&a, &b) == OV_EINVAL; b.ready_state = 4;
    a.init_err = -3; ok = ok && ov_crosslap(&a, &b) == -3; a.init_err = 0;
    b.prime_err = -137; ok = ok && ov_crosslap(&a, &b) == -137; b.prime_err = 0;
    g_dumps = 0;
    ok = ok && ov_crosslap(&a, &b) == 0 && g_dumps == 2;
    // n1 = 8, n2 = 4 -> n = 4 with w2 = 0.5: d = d*0.25 + 10*0.75
    ok = ok && l0[0] == 8.0f && l1[3] == 8.5f && l0[4] == 2.0f;
    if (!ok) { std::printf("00c8c3e0_TEST FAIL\n"); return 1; }
    std::printf("00c8c3e0_TEST PASS\n");
    return 0;
}
}   // namespace model
int main()
{
    if (!row::RowObject()) { std::printf("00c8c3e0_TEST FAIL (object)\n"); return 1; }
    return model::Model();
}
