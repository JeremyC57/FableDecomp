// Behaviour test of the option S thin row 0x00C55070 (CSalRenderPanDelaySSE2::CSalRenderPanDelaySSE2, the out-of-line COMDAT copy of the
// inline constructor kept by the CreateRenderer translation unit): the unit's own test, linked against the unit object. The C_HRTF_DELAY
// checks construct a CSalRenderPanDelaySSE2 through that constructor (base constructor 0x00C6CA20, then the class's own Process /
// ClearFilterHistory through the vtable it stores).
// Behaviour test of CSalSw3DVoice::CreateRenderer (0x00C55270), linked against the row object, over the shared headers: the CPU is
// detected once; with SSE2 the full-HRTF / HRTF-delay / volume-pan / disabled renderers are the SSE2 classes, without it the MMX / C ones;
// each `new` asks CodaMalloc for the class size (0xC6C / 0x214 / 0x78 / 0x38, 0x66C for the MMX HRTF); a failed allocation gives null
// without running a constructor. The four-tap SIMD constructors are expanded in the row: the test sees the PanDelay base constructor and
// then the SIMD class's own Process / ClearFilterHistory through the vtable the row stored.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALRENDER_MEMBERS
#include "engine/CSalSw3DVoice.h"
#include "engine/CSalRender.h"
#include "engine/CSalRenderHrtfSSE2.h"       // the full-HRTF renderers
#include "engine/CSalRenderHrtfMMX.h"
#include "engine/CSalRenderPanDelaySSE2.h"   // the HRTF-delay panners
#include "engine/CSalRenderPanDelayMMX.h"
#include "engine/CSalRenderDisableSSE2.h"    // the plain-gain renderers
#include "engine/CSalRenderDisableMMX.h"
#include "engine/CSalRenderPanSSE2.h"        // the volume panners
#include "engine/CSalRenderPanMMX.h"
#include "engine/CSalCpuInfo.h"
#include <cstdio>
#include <cstdlib>
static int g_detects = 0, g_mallocs = 0; static unsigned int g_lastSize = 0; static bool g_failAlloc = false;
static unsigned long g_ctor = 0, g_call = 0; static void* g_block = 0; static int g_frees = 0, g_wrongFrees = 0;
bool CSalCpuInfo::m_bInitialized = false;                                   // 0x0143BC78
bool CSalCpuInfo::m_bHasMMX = true;                                         // 0x0143BC7A
bool CSalCpuInfo::m_bHasSSE2 = false;                                       // 0x0143BC7D
static bool* g_pHasSSE2 = 0;
void CSalCpuInfo::Initialize() { ++g_detects; m_bInitialized = true; g_pHasSSE2 = &m_bHasSSE2; }   // the test sets the private flag through the pointer
extern "C" void* __cdecl CodaMalloc(unsigned int n) { ++g_mallocs; g_lastSize = n; g_block = g_failAlloc ? 0 : std::malloc(n); return g_block; }
extern "C" void __cdecl CodaFree(void* p) { ++g_frees; if (p == g_block) std::free(p); else ++g_wrongFrees; }
// The out-of-line members of the renderer classes are stubs that record which one ran (the ids are the retail addresses).

CSalRender::CSalRender() : m_fGain(0.0f), m_bUpdate(false) { }
CSalRender::~CSalRender() { }
void CSalRender::ClearFilterHistory() { }
static bool g_throw = false;
#define STUB_CTOR(C, id) C::C() { g_ctor = id; if (g_throw) throw 1; }
#define STUB_DTOR(C) C::~C() { }
#define STUB_PROC(C, id) void C::Process(const short*, int*(&)[4]) { g_call = id; }
#define STUB_GAINPOS(C) void C::SetGain(float, const float*, bool) { } void C::SetPosition(float, float, float, float, const float*, bool, bool) { }
STUB_CTOR(CSalRenderPanDelay, 0x00C6CA20) STUB_DTOR(CSalRenderPanDelay) STUB_PROC(CSalRenderPanDelay, 0x00C6CC60) STUB_GAINPOS(CSalRenderPanDelay)
void CSalRenderPanDelay::ClearFilterHistory() { g_call = 0x00C6CAD0; }
STUB_CTOR(CSalRenderPan, 0x00C6D9D0) STUB_DTOR(CSalRenderPan) STUB_PROC(CSalRenderPan, 0x00C6DBA0) STUB_GAINPOS(CSalRenderPan)
STUB_CTOR(CSalRenderDisable, 0x00C6E760) STUB_DTOR(CSalRenderDisable) STUB_PROC(CSalRenderDisable, 0x00C6E8F0) STUB_GAINPOS(CSalRenderDisable)
STUB_CTOR(CSalRenderHrtfSSE2, 0x00C70B00) STUB_DTOR(CSalRenderHrtfSSE2) STUB_PROC(CSalRenderHrtfSSE2, 0x00C70E50) STUB_GAINPOS(CSalRenderHrtfSSE2)
void CSalRenderHrtfSSE2::ClearFilterHistory() { g_call = 0x00C70BC0; }
STUB_CTOR(CSalRenderHrtfMMX, 0x00C70120) STUB_DTOR(CSalRenderHrtfMMX) STUB_PROC(CSalRenderHrtfMMX, 0x00C70480) STUB_GAINPOS(CSalRenderHrtfMMX)
void CSalRenderHrtfMMX::ClearFilterHistory() { g_call = 0x00C701E0; }
STUB_PROC(CSalRenderPanDelaySSE2, 0x00C6D630) void CSalRenderPanDelaySSE2::ClearFilterHistory() { g_call = 0x00C6D560; }
STUB_PROC(CSalRenderPanDelayMMX, 0x00C6F3E0) void CSalRenderPanDelayMMX::ClearFilterHistory() { g_call = 0x00C6F300; }
STUB_PROC(CSalRenderPanSSE2, 0x00C6E410)
STUB_PROC(CSalRenderPanMMX, 0x00C6F990)
STUB_PROC(CSalRenderDisableSSE2, 0x00C6EEF0)
STUB_PROC(CSalRenderDisableMMX, 0x00C6FE10)
// CreateRenderer is private: the test reaches it through CSalSw3DVoice::Create (row 0x00C556E0, not linked here), defined as a test entry.
static CHRTFMODE g_entryMode; static CSalRender* g_result;
int CSalSw3DVoice::Create(const CCodaSource*) { g_result = CreateRenderer(g_entryMode); return 0; }
static unsigned char g_voice[0x248];
static CSalRender* Make(int mode)
{
    g_ctor = 0; g_call = 0; g_lastSize = 0; g_entryMode = static_cast<CHRTFMODE>(mode);
    reinterpret_cast<CSalSw3DVoice*>(g_voice)->CSalSw3DVoice::Create(0);
    return g_result;
}
static bool Check(int mode, unsigned int size, unsigned long ctor, unsigned long process, unsigned long clear)
{
    CSalRender* r = Make(mode);
    if (!r || g_lastSize != size || g_ctor != ctor) return false;
    int* out[4] = { 0, 0, 0, 0 };
    r->Process(0, out);
    bool ok = g_call == process;
    g_call = 0; r->ClearFilterHistory(); ok = ok && g_call == clear;
    std::free(r);
    return ok;
}
// A constructor that throws: the unwind function of its `new` (0x01216180 .. 0x012161CD, one for each of the eight) gives the block back, once, and the
// exception goes on to the caller.
static bool Throws(int mode, unsigned long ctor)
{
    bool caught = false; int frees = g_frees; g_throw = true; g_result = 0;
    try { Make(mode); } catch (int) { caught = true; }
    g_throw = false;
    return caught && g_ctor == ctor && g_frees == frees + 1 && g_wrongFrees == 0 && !g_result;
}
static bool AllThrow(unsigned long full) { return Throws(C_HRTF_FULL, full) && Throws(C_HRTF_DELAY, 0x00C6CA20) && Throws(C_HRTF_VOLPAN, 0x00C6D9D0) && Throws(C_HRTF_DISABLED, 0x00C6E760); }
// The row's own function, the out-of-line copy of the constructor, called directly.
#pragma comment(linker, "/alternatename:@Construct@4=??0CSalRenderPanDelaySSE2@@QAE@XZ")
extern "C" void* __fastcall Construct(void* self);
static bool Own()
{
    static unsigned char memory[0x218]; int* out[4] = { 0, 0, 0, 0 }; g_ctor = 0; g_call = 0;
    if (Construct(memory) != memory || g_ctor != 0x00C6CA20) return false;
    CSalRender* r = reinterpret_cast<CSalRender*>(memory); r->Process(0, out); bool ok = g_call == 0x00C6D630; g_call = 0; r->ClearFilterHistory(); return ok && g_call == 0x00C6D560;
}
int main()
{
    bool ok = true;
    // MMX / C (no SSE2); the CPU is detected on the first call only
    ok = ok && Check(C_HRTF_FULL, 0x66c, 0x00C70120, 0x00C70480, 0x00C701E0) && g_detects == 1;
    ok = ok && Check(C_HRTF_DELAY, 0x214, 0x00C6CA20, 0x00C6F3E0, 0x00C6F300) && g_detects == 1;
    ok = ok && Check(C_HRTF_VOLPAN, 0x78, 0x00C6D9D0, 0x00C6F990, 0);
    ok = ok && Check(C_HRTF_DISABLED, 0x38, 0x00C6E760, 0x00C6FE10, 0);
    ok = ok && Check(7, 0x38, 0x00C6E760, 0x00C6FE10, 0);
    ok = ok && AllThrow(0x00C70120);
    // SSE2
    *g_pHasSSE2 = true;
    ok = ok && Check(C_HRTF_FULL, 0xc6c, 0x00C70B00, 0x00C70E50, 0x00C70BC0);
    ok = ok && Check(C_HRTF_DELAY, 0x214, 0x00C6CA20, 0x00C6D630, 0x00C6D560);
    ok = ok && Check(C_HRTF_VOLPAN, 0x78, 0x00C6D9D0, 0x00C6E410, 0);
    ok = ok && Check(C_HRTF_DISABLED, 0x38, 0x00C6E760, 0x00C6EEF0, 0) && g_detects == 1;
    ok = ok && AllThrow(0x00C70B00) && Own();
    // a failed allocation: null, no constructor
    g_failAlloc = true; int before = g_mallocs;
    ok = ok && Make(C_HRTF_DELAY) == 0 && g_ctor == 0 && g_mallocs == before + 1 && g_lastSize == 0x214;
    if (!ok) { std::printf("00c55070_TEST FAIL\n"); return 1; }
    std::printf("00c55070_TEST PASS\n");
    return 0;
}
