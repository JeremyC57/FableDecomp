// Behaviour test for libvorbis vorbisfile.c _ov_d_seek_lap (0x00C8C730; the double-position twin of the 64-bit seeker 0x00C8C580): OV_EINVAL below OPENED, the init/seek/prime
// errors returned as they come; otherwise the lapping data of the old link (n1 = blocksize >> (1 + halfrate) samples per
// channel) is saved, the seeker runs, and _ov_splice cross-fades it into the new link's first block with the squared
// window of the shorter block (channels the old link lacks are windowed from zero). alloca is a bump allocator here.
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
#pragma comment(linker,"/alternatename:@ogg_sync_buffer@8=_not_called")
#pragma comment(linker,"/alternatename:@ogg_sync_init@4=_not_called")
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
static Play* g_play[2]; static const char* g_work; static int g_wrong, g_shown, g_order; static int64 g_pages[4], g_in, g_offsets[2] = { 0, 1000 }; static int g_page;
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
int64 __fastcall ogg_page_granulepos(Page*) { if (g_page > 2) { ++g_wrong; return -1; } return g_pages[g_page++]; }          // the pages of a seek end at these places
int __fastcall ogg_stream_packetpeek(void* os, Packet* op) { if (!Of(os, STREAM_AT)) ++g_wrong; op->Granule = g_pages[0]; return 1; }
int __fastcall ogg_sync_reset(void*) { return 0; }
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
int __fastcall vorbis_synthesis_halfrate_p(Info* vi) { return ((Play*)vi->Setup)->Half; }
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
static Play a;
// ov_time_seek_page 0x00C8B880 is the real one of the object. At RATE samples a second and with the link's own start at 20, the time of `sample` has to lead to
// the place 20 + sample: the first page ends one sample before it, the second at it, and the third page read is the first one again. A seek to any other
// place reads fewer or more pages.
enum { RATE = 1 << 20 };
static int Lap(const char* script, int before, int sample, int half, int next)
{
    Set(a, before ? OPEN : READY, script, before + 3, 10.0f, 16, 0.5f); a.F.Offsets = g_offsets; a.I.Rate = RATE; a.Half = half; a.NextBlock = next;
    int64 to = 20 + sample; g_pages[0] = to - 1; g_pages[1] = to; g_pages[2] = to + 1; g_page = 0; g_wrong = 0; return ov_time_seek_page_lap(&a.F, (double)sample / RATE);
}
static bool RowObject()
{
    g_play[0] = &a; g_play[1] = 0;
    Set(a, OPEN - 1, "", 0, 0, 16, 0); if (ov_time_seek_page_lap(&a.F, 2.5) != OV_EINVAL) return false;
    Set(a, OPEN, "", 0, 0, 16, 0); g_page = 0; if (ov_time_seek_page_lap(&a.F, 2.5) != OV_EOF || a.Restarts) return false;
    // eight samples are kept, then the seek, then one packet
    if (Lap("aaaha", 0, 250, 0, 0) != 0 || g_page != 2 || a.Pages || a.Ins != 1 || a.Restarts != 1 || a.F.PcmOffset != 249 || a.Waiting != 3 || a.At != 8 || *a.Script || !Spliced(a, a, 0, 8, 0.25f)) return false;
    if (Lap("aaaha", 0, 475, 0, 6) != 0 || a.F.PcmOffset != 474 || a.At != 8 || !Spliced(a, a, 0, 3, 0.25f)) return false;                          // the block after the seek is the smaller one
    if (Lap("haaa.a", 1, 50, 1, 0) != 0 || a.F.PcmOffset != 49 || a.Inits != 1 || a.At != 4 || a.Pages || !Spliced(a, a, 0, 4, 0.25f)) return false;    // half rate: four samples
    if (Lap("aaaa", 0, -1, 0, 0) != OV_EINVAL || a.Lap[0][0] != 1000.0f || a.Script[0] != 'a' || a.Restarts || g_page) return false;             // the seek fails: before the start
    if (Lap("aaaa", 0, 501, 0, 0) != OV_EINVAL || a.Lap[0][0] != 1000.0f || a.Script[0] != 'a' || a.Restarts || g_page) return false;             // and behind the end
    if (Lap("aaa", 0, 250, 0, 0) != OV_EOF || a.Restarts != 1 || a.Lap[0][0] != 1000.0f) return false;                                                // nothing after the seek
    return !g_wrong;
}
}   // namespace row

// ---- the model
namespace model {
#if defined(_MSC_VER)
typedef __int64 ogg_int64_t;
#else
typedef long long ogg_int64_t;
#endif
#define NULL 0
#define OV_EINVAL -131
#define OPENED 2
static char g_arena[4096]; static unsigned int g_used = 0;
static void* alloca_(unsigned int n) { void* p = g_arena + g_used; g_used += (n + 7) & ~7u; return p; }
struct vorbis_info { int version; int channels; long rate; int blocksize; };
struct vorbis_dsp_state { int dummy; };
struct OggVorbis_File { int ready_state; vorbis_info* vi; vorbis_dsp_state vd; };
static int g_initset = 0, g_initprime = 0, g_seekResult = 0, g_hs = 0;
static double g_seekPos = -1.0;
static vorbis_info g_vi1, g_vi2; static vorbis_info* g_current = &g_vi1;
static float g_w1[8], g_w2[8];
static float g_pcmData[3][8]; static float* g_pcm[3] = { g_pcmData[0], g_pcmData[1], g_pcmData[2] };
static int _ov_initset(OggVorbis_File*) { return g_initset; }
static int _ov_initprime(OggVorbis_File*) { return g_initprime; }
static vorbis_info* ov_info(OggVorbis_File*, int) { return g_current; }
static int ov_halfrate_p(OggVorbis_File*) { return g_hs; }
static int vorbis_info_blocksize(vorbis_info* vi, int) { return vi->blocksize; }
static float* vorbis_window(vorbis_dsp_state*, int) { return g_current == &g_vi1 ? g_w1 : g_w2; }
static int vorbis_synthesis_lapout(vorbis_dsp_state*, float*** pcm) { *pcm = g_pcm; return 8; }
static void _ov_getlap(OggVorbis_File*, vorbis_info* vi, vorbis_dsp_state*, float** lappcm, int lapsize)
{
    for (int c = 0; c < vi->channels; ++c) for (int i = 0; i < lapsize; ++i) lappcm[c][i] = 10.0f * (c + 1);
}
static int seeker(OggVorbis_File*, double pos) { g_seekPos = pos; g_current = &g_vi2; return g_seekResult; }
static void _ov_splice(float **pcm,float **lappcm,
                       int n1, int n2,
                       int ch1, int ch2,
                       float *w1, float *w2){
  int i,j;
  float *w=w1;
  int n=n1;
  if(n1>n2){
    n=n2;
    w=w2;
  }
  for(j=0;j<ch1 && j<ch2;j++){
    float *s=lappcm[j];
    float *d=pcm[j];
    for(i=0;i<n;i++){
      float wd=w[i]*w[i];
      float ws=1.-wd;
      d[i]=d[i]*wd + s[i]*ws;
    }
  }
  for(;j<ch2;j++){
    float *d=pcm[j];
    for(i=0;i<n;i++){
      float wd=w[i]*w[i];
      d[i]=d[i]*wd;
    }
  }
}
static int _ov_d_seek_lap(OggVorbis_File *vf,double pos,
                          int (*localseek)(OggVorbis_File *,double)){
  vorbis_info *vi;
  float **lappcm;
  float **pcm;
  float *w1,*w2;
  int n1,n2,ch1,ch2,hs;
  int i,ret;
  if(vf->ready_state<OPENED)return(OV_EINVAL);
  ret=_ov_initset(vf);
  if(ret)return(ret);
  vi=ov_info(vf,-1);
  hs=ov_halfrate_p(vf);
  ch1=vi->channels;
  n1=vorbis_info_blocksize(vi,0)>>(1+hs);
  w1=vorbis_window(&vf->vd,0);
  lappcm=(float **)alloca_(sizeof(*lappcm)*ch1);
  for(i=0;i<ch1;i++)
    lappcm[i]=(float *)alloca_(sizeof(**lappcm)*n1);
  _ov_getlap(vf,vi,&vf->vd,lappcm,n1);
  ret=localseek(vf,pos);
  if(ret)return ret;
  ret=_ov_initprime(vf);
  if(ret)return(ret);
  vi=ov_info(vf,-1);
  ch2=vi->channels;
  n2=vorbis_info_blocksize(vi,0)>>(1+hs);
  w2=vorbis_window(&vf->vd,0);
  vorbis_synthesis_lapout(&vf->vd,&pcm);
  _ov_splice(pcm,lappcm,n1,n2,ch1,ch2,w1,w2);
  return(0);
}
static int fail(const char* why) { std::printf("Batch_InvokeWithStackArgs_c8c730_TEST FAIL: %s\n", why); return 1; }
static int Model()
{
    OggVorbis_File vf; vf.ready_state = 1;
    if (_ov_d_seek_lap(&vf, 5.0, seeker) != OV_EINVAL || g_seekPos != -1.0) return fail("not opened");
    vf.ready_state = 4; g_initset = -3;
    if (_ov_d_seek_lap(&vf, 5.0, seeker) != -3 || g_seekPos != -1.0) return fail("initset error");
    g_initset = 0; g_seekResult = -7;
    if (_ov_d_seek_lap(&vf, 5.0, seeker) != -7 || g_seekPos != 5.0) return fail("seek error");
    g_seekResult = 0; g_initprime = -2; g_current = &g_vi1;
    g_vi1.channels = 1; g_vi1.blocksize = 16;
    if (_ov_d_seek_lap(&vf, 6.5, seeker) != -2) return fail("prime error");
    // the splice: old link 2 channels / 16-sample blocks (n1 = 8), new link 3 channels / 8-sample blocks (n2 = 4)
    g_initprime = 0; g_current = &g_vi1; g_vi1.channels = 2; g_vi1.blocksize = 16; g_vi2.channels = 3; g_vi2.blocksize = 8;
    for (int i = 0; i < 8; ++i) { g_w1[i] = 0.25f; g_w2[i] = 0.5f; }
    for (int c = 0; c < 3; ++c) for (int i = 0; i < 8; ++i) g_pcmData[c][i] = 2.0f;
    if (_ov_d_seek_lap(&vf, 12.375, seeker) != 0 || g_seekPos != 12.375) return fail("full path");
    // n = n2 = 4 with w2 = 0.5: wd = 0.25; d = 2 * 0.25 + s * 0.75
    for (int i = 0; i < 4; ++i) {
        if (std::fabs(g_pcmData[0][i] - (0.5f + 7.5f)) > 1e-4f || std::fabs(g_pcmData[1][i] - (0.5f + 15.0f)) > 1e-4f
            || std::fabs(g_pcmData[2][i] - 0.5f) > 1e-4f) return fail("splice values");
    }
    if (g_pcmData[0][4] != 2.0f || g_pcmData[2][7] != 2.0f) return fail("splice length");
    // halfrate halves both lap lengths: n1 = 16 >> 2 = 4, n2 = 8 >> 2 = 2; w = w2 as n1 > n2
    g_hs = 1; g_current = &g_vi1;
    for (int c = 0; c < 3; ++c) for (int i = 0; i < 8; ++i) g_pcmData[c][i] = 2.0f;
    if (_ov_d_seek_lap(&vf, 0.5, seeker) != 0 || g_pcmData[0][1] == 2.0f || g_pcmData[0][2] != 2.0f) return fail("halfrate");
    std::printf("Batch_InvokeWithStackArgs_c8c730_TEST PASS\n");
    return 0;
}
}   // namespace model
int main()
{
    if (!row::RowObject()) { std::printf("00c8c730_TEST FAIL (object)\n"); return 1; }
    return model::Model();
}
