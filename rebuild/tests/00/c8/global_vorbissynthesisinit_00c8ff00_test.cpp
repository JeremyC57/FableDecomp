// Behaviour test for libvorbis block.c _vds_shared_init (0x00C8F200) and its callers vorbis_analysis_init (0x00C8F5F0) /
// vorbis_synthesis_init (0x00C8FF00): decode/encode set-up of the DSP state (reduced model: windows, PCM storage, centre).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cstdarg>
// ---- The row's own object (block.c: both init functions and the shared one). The other functions and tables of libvorbis are stand-ins that write down what they got.
namespace row {
struct Look { int BlockFlag; };
struct Setup { long Block[2]; int Modes, Maps, Floors, Residues, Books, Psys; void* ModeParam[64]; int MapType[64]; void* MapParam[64]; int FloorType[64]; void* FloorParam[64]; int ResidueType[64];
    void* ResidueParam[64]; void* Book[256]; char* FullBooks; Look* Psy[4]; int PsyGlobal; unsigned char Gap[0xe78 - 0xb38]; int Half; };
struct Info { int Version, Channels; long Rate, Upper, Nominal, Lower, Window; Setup* Codec; };
struct Private;
struct Dsp { int Analysis; Info* Vi; float** Pcm; float** PcmRet; int Storage, Current, Returned, Extra, Eof; long LW, W, NW, CenterW; __int64 Places[6]; Private* Backend; };
struct Private { char* Envelope; int Window[2]; void** Transform[2]; int Fft[2][3]; int ModeBits; void** Floors; void** Residues; char* Psy; void* Global; unsigned char* Header[3]; int Pad; unsigned char Bits[0x68]; unsigned char Count[8]; };
static Setup g_setup; static Info g_info; static Dsp g_dsp; static Look g_look[2]; static char g_log[600]; static int g_len, g_book[3], g_global, g_lookResult[8], g_lookCount;
static char g_heap[65536]; static unsigned g_used;
static char g_sizes[400]; static int g_sizesLength;                    // every block the functions ask for
static void* Take(unsigned n, int fill) { void* p = g_heap + g_used; g_used += (n + 15) & ~15u; std::memset(p, fill, n); return p; }
static void* __cdecl Malloc(unsigned n) { g_sizesLength += std::sprintf(g_sizes + g_sizesLength, "%u ", n); return Take(n, 0x77); }
static void* __cdecl Calloc(unsigned a, unsigned b) { g_sizesLength += std::sprintf(g_sizes + g_sizesLength, "%ux%u ", a, b); return Take(a * b, 0); }
static void Note(const char* form, ...) { va_list a; va_start(a, form); g_len += std::vsprintf(g_log + g_len, form, a); va_end(a); }
static int Name(const void* p) { for (int i = 0; i < 3; ++i) if (p == &g_book[i]) return i; return -1; }
static void* g_mdct[2]; static int g_mdctCount;
struct Functions { void* Pack; void* Unpack; void* (__fastcall* Look)(Dsp*, void*); };
static void* Made(char kind, int type, Dsp* v, void* param) { Note("%c%d%s%d ", kind, type, v == &g_dsp ? ":" : "?", *(int*)param); return &g_lookResult[g_lookCount++]; }
static void* __fastcall Floor0(Dsp* v, void* p) { return Made('f', 0, v, p); }   static void* __fastcall Floor1(Dsp* v, void* p) { return Made('f', 1, v, p); }
static void* __fastcall Residue0(Dsp* v, void* p) { return Made('r', 0, v, p); } static void* __fastcall Residue1(Dsp* v, void* p) { return Made('r', 1, v, p); }
static void* __fastcall Residue2(Dsp* v, void* p) { return Made('r', 2, v, p); }
static Functions g_functions[5] = { { 0, 0, Floor0 }, { 0, 0, Floor1 }, { 0, 0, Residue0 }, { 0, 0, Residue1 }, { 0, 0, Residue2 } };
static int Of(const void* p, const void* base, int size) { return (int)((const char*)p - (const char*)base) / size; }
}
extern "C" {
using namespace row;
Functions* _floor_P[2] = { g_functions, g_functions + 1 }; Functions* _residue_P[3] = { g_functions + 2, g_functions + 3, g_functions + 4 };
void* (__cdecl* _imp__malloc)(unsigned) = Malloc; void* (__cdecl* _imp__calloc)(unsigned, unsigned) = Calloc;                          // the imports
void __fastcall mdct_init(void* lookup, int n) { if (g_mdctCount < 2) g_mdct[g_mdctCount++] = lookup; Note("m%d ", n); }
void __fastcall drft_init(void* lookup, int n) { Note("d%d:%d ", Of(lookup, g_dsp.Backend->Fft, 12), n); }
int __fastcall vorbis_book_init_encode(void* book, const void* from) { Note("e%d:%d ", Of(book, g_setup.FullBooks, 0x2c), Name(from)); return 0; }
int __fastcall vorbis_book_init_decode(void* book, const void* from) { Note("b%d:%d ", Of(book, g_setup.FullBooks, 0x2c), Name(from)); return 0; }
void __fastcall vorbis_staticbook_destroy(void* book) { Note("x%d ", Name(book)); }
void __fastcall _vp_psy_init(void* p, Look* vi, int* all, int n, long rate) { Note("p%d:%d:%d:%d:%ld ", Of(p, g_dsp.Backend->Psy, 0x30), Of(vi, g_look, 4), all == &g_setup.PsyGlobal, n, rate); }
void* __fastcall _vp_global_look(Info* vi) { Note("g%d ", vi == &g_info); return &g_global; }
void __fastcall _ve_envelope_init(void* e, Info* vi) { Note("v%d:%d ", e == g_dsp.Backend->Envelope, vi == &g_info); ((char*)e)[0xb3] = 9; }
void __fastcall vorbis_bitrate_init(Info* vi, void* bits) { Note("i%d:%d ", vi == &g_info, bits == g_dsp.Backend->Bits); }
int __fastcall vorbis_synthesis_restart(Dsp* v) { Note("z%d ", v == &g_dsp); return -1; }
int __fastcall vorbis_analysis_init(Dsp* v, Info* vi);
int __fastcall vorbis_synthesis_init(Dsp* v, Info* vi);
}
namespace row {
static bool Run(bool analysis, int half, bool books, const char* sizes, const char* wanted)
{
    static int params[5] = { 10, 11, 20, 21, 22 }; static const int residue[3] = { 2, 0, 1 }; int i; static char old[8];
    std::memset(&g_setup, 0, sizeof g_setup); std::memset(&g_dsp, 0x55, sizeof g_dsp); g_info.Channels = 2; g_info.Rate = 44100; g_info.Codec = &g_setup; g_len = 0; g_log[0] = 0; g_used = 0; g_sizesLength = 0; g_sizes[0] = 0; g_mdctCount = 0; g_lookCount = 0;
    Setup& s = g_setup; s.Block[0] = 256; s.Block[1] = 2048; s.Modes = 3; s.Floors = 2; s.Residues = 3; s.Books = 3; s.Psys = 2; s.Half = half; s.FullBooks = books ? old : 0; g_look[1].BlockFlag = 1;
    for (i = 0; i < 2; ++i) { s.FloorType[i] = 1 - i; s.FloorParam[i] = &params[i]; s.Psy[i] = &g_look[i]; } for (i = 0; i < 3; ++i) { s.ResidueType[i] = residue[i]; s.ResidueParam[i] = &params[2 + i]; s.Book[i] = &g_book[i]; }
    if ((analysis ? vorbis_analysis_init(&g_dsp, &g_info) : vorbis_synthesis_init(&g_dsp, &g_info)) != 0 || std::strcmp(g_log, wanted) || std::strcmp(g_sizes, sizes)) { std::printf("%s\n%s\n", g_log, g_sizes); return false; }
    Dsp& d = g_dsp; Private* b = d.Backend;
    if (d.Analysis != analysis || d.Vi != &g_info || d.Storage != 2048 || d.Current != 1024 || d.CenterW != 1024 || d.LW || d.W || d.NW || d.Returned || d.Extra || d.Eof || d.PcmRet == d.Pcm) return false;
    for (i = 0; i < 6; ++i) if (d.Places[i]) return false;
    for (i = 0; i < 2048; ++i) if (d.Pcm[0][i] != 0 || d.Pcm[1][i] != 0) return false;
    if (d.Pcm[1] < d.Pcm[0] + 2048 || b->Window[0] != 2 || b->Window[1] != 5 || b->ModeBits != 2 || b->Transform[0][0] != g_mdct[0] || b->Transform[1][0] != g_mdct[1] || b->Header[0] || b->Header[2]) return false;
    for (i = 0; i < 5; ++i) if ((i < 2 ? b->Floors[i] : b->Residues[i - 2]) != &g_lookResult[i]) return false;
    for (i = 0; i < 3; ++i) if (s.Book[i] != (analysis || books ? &g_book[i] : 0)) return false;
    return analysis ? b->Global == &g_global && b->Envelope[0xb3] == 9 && b->Envelope[0] == 0 && b->Psy != 0 : b->Global == 0 && b->Envelope == 0 && b->Psy == 0;
}
static bool RowObject()
{
    g_info.Codec = 0; if (vorbis_analysis_init(&g_dsp, &g_info) != 1 || vorbis_synthesis_init(&g_dsp, &g_info) != 1 || g_len) return false;
#define START "1x192 1x4 1x4 1x20 1x20 "
#define END "8 8 2048x4 2048x4 2x4 3x4 "
#define LOOKS "f1:10 f0:11 r2:20 r0:21 r1:22 "
    return Run(true, 0, false, START "3x44 2x48 " END "1x180 ", "m256 m2048 d0:256 d1:2048 e0:0 e1:1 e2:2 p0:0:1:128:44100 p1:1:1:1024:44100 " LOOKS "g1 v1:1 i1:1 ")
        && Run(true, 1, true, START "2x48 " END "1x180 ", "m128 m1024 d0:256 d1:2048 p0:0:1:128:44100 p1:1:1:1024:44100 " LOOKS "g1 v1:1 i1:1 ")
        && Run(false, 0, false, START "3x44 " END, "m256 m2048 b0:0 x0 b1:1 x1 b2:2 x2 " LOOKS "z1 ") && Run(false, 1, true, START END, "m128 m1024 " LOOKS "z1 ");
}
}   // namespace row

// ---- the model
namespace model {
static int ilog2(unsigned int v) { int ret = 0; if (v) --v; while (v) { ret++; v >>= 1; } return ret; }
struct ci_t { long blocksizes[2]; int modes, halfrate_flag; };
struct vi_t { int channels; long rate; ci_t* codec_setup; };
struct priv_t { int window[2]; int modebits; void* psy_g_look; void* ve; };
struct v_t { vi_t* vi; float** pcm; int pcm_storage, pcm_current, centerW, lW, W, analysisp, restarted; priv_t* backend_state; };
static int _vds_shared_init(v_t* v, vi_t* vi, int encp)
{
    ci_t* ci = vi->codec_setup;
    if (ci == 0) return 1;
    std::memset(v, 0, sizeof(*v));
    priv_t* b = v->backend_state = (priv_t*)std::calloc(1, sizeof(priv_t));
    v->vi = vi; b->modebits = ilog2(ci->modes);
    b->window[0] = ilog2(ci->blocksizes[0]) - 6; b->window[1] = ilog2(ci->blocksizes[1]) - 6;
    if (encp) v->analysisp = 1;
    v->pcm_storage = ci->blocksizes[1];
    v->pcm = (float**)std::malloc(vi->channels * sizeof(*v->pcm));
    for (int i = 0; i < vi->channels; i++) v->pcm[i] = (float*)std::calloc(v->pcm_storage, sizeof(float));
    v->lW = 0; v->W = 0; v->centerW = ci->blocksizes[1] / 2; v->pcm_current = v->centerW;
    return 0;
}
static int vorbis_analysis_init(v_t* v, vi_t* vi)
{
    if (_vds_shared_init(v, vi, 1)) return 1;
    priv_t* b = v->backend_state; b->psy_g_look = vi; b->ve = std::calloc(1, 0xb4);
    return 0;
}
static int vorbis_synthesis_init(v_t* v, vi_t* vi) { if (_vds_shared_init(v, vi, 0)) return 1; v->restarted = 1; return 0; }
static int Model()
{
    ci_t ci = { { 256, 2048 }, 2, 0 }; vi_t vi = { 2, 44100, &ci }; v_t v;
    if (vorbis_synthesis_init(&v, &vi) != 0 || !v.restarted || v.analysisp || v.pcm_storage != 2048 || v.centerW != 1024
        || v.pcm_current != 1024 || v.backend_state->window[0] != 2 || v.backend_state->window[1] != 5 || v.backend_state->modebits != 1)
    { std::printf("00c8ff00_TEST FAIL\n"); return 1; }
    if (vorbis_analysis_init(&v, &vi) != 0 || !v.analysisp || !v.backend_state->ve) { std::printf("00c8ff00_TEST FAIL\n"); return 1; }
    vi.codec_setup = 0;
    if (vorbis_analysis_init(&v, &vi) != 1 || vorbis_synthesis_init(&v, &vi) != 1) { std::printf("00c8ff00_TEST FAIL\n"); return 1; }
    std::printf("00c8ff00_TEST PASS\n"); return 0;
}
}   // namespace model
int main()
{
    if (!row::RowObject()) { std::printf("00c8ff00_TEST FAIL (object)\n"); return 1; }
    return model::Model();
}
