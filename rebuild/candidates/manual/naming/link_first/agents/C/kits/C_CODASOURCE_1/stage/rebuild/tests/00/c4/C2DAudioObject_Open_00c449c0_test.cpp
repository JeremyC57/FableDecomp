// CCoda2DSource::Create on the row's own source: base Create, the cleared 2D record with its reverb level, the software voice, then CreateParams.
#include <stdio.h>
#define private public
#define protected public
#include "../src/compiled/00/c4/C2DAudioObject_Open_00c449c0.cpp"
#undef private
#undef protected
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
_CCAPS g_SalCaps; CCodaContext CODA;
static int g_error, g_allocations, g_allocateResult; static CSalVoice* g_voice = (CSalVoice*)0x4560;
void CCodaContext::SetError(int error) { g_error = error; }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
static int g_released, g_params; static bool g_baseResult = true;
int CSalContext::AllocateSw2DVoice(const CCodaSource*, CSalVoice** voice) { ++g_allocations; if (g_allocateResult) return g_allocateResult; *voice = g_voice; return 0; }
bool CCodaSource::Create(unsigned int caps) { m_ffCaps = caps; m_ffStatus = 0x100000; m_pVoice = 0; return g_baseResult; }
bool CCoda2DSource::CreateParams() { ++g_params; return true; }
static void FABLE_STDCALL Released() { ++g_released; }
int main()
{
    static double memory[80]; static void* table[9]; CCoda2DSource* source = (CCoda2DSource*)memory;
    static char context[0x200]; At<void*>(&CODA, 4) = context;
    for (int i = 0; i < 9; ++i) table[i] = (void*)Released;                     // the row calls slot 4 only (Release)
    At<void**>(memory, 0) = table;
    g_SalCaps.HW2DVoice.nFreeVoices = 4; g_SalCaps.HW2DVoice.ffCaps = 0x81; g_SalCaps.SW2DVoice.nFreeVoices = -1;
    source->m_2D.fPan = 3.0f; source->m_2D.pSpeakerGains = &source->m_SpeakerGains; source->m_2D.iReverbLevel = 9;
    int ok = source->CCoda2DSource::Create(0x81);                               // hardware can serve it: no voice taken
    ok &= source->m_2D.fPan == 0.0f && source->m_2D.pSpeakerGains == 0 && source->m_2D.iReverbLevel == 0 && g_allocations == 0 && g_params == 1;
    ok &= source->CCoda2DSource::Create(2);                                     // a cap that the hardware lacks
    ok &= source->m_2D.iReverbLevel == -10000 && g_allocations == 1 && source->m_pVoice == g_voice && source->m_ffStatus == 0x120000;
    g_SalCaps.SW2DVoice.nFreeVoices = 8;
    ok &= source->CCoda2DSource::Create(2) && g_allocations == 1;               // limited software voices: not at once
    g_SalCaps.SW2DVoice.nFreeVoices = -1; g_allocateResult = -9; g_params = 0;
    ok &= !source->CCoda2DSource::Create(2) && g_error == -9 && g_released == 1 && g_params == 0;
    g_baseResult = false; g_allocations = 0;
    ok &= !source->CCoda2DSource::Create(2) && g_allocations == 0;
    if (!ok) { printf("00c449c0_TEST FAIL\n"); return 1; }
    printf("00c449c0_TEST PASS\n"); return 0;
}
