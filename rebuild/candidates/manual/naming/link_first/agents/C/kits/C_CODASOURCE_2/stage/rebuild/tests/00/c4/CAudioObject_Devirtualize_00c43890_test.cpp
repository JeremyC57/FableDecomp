// CCodaSource::SetPreMixCallback on the row's own source: the function is stored, and the mixing bit goes with the count of the voice.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_Devirtualize_00c43890.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
CCodaContext CODA; static int g_dec, g_inc, g_release;
void CSalPlatform::DecPlayingVoices(const CSalVoice*) { ++g_dec; }
void CSalContext::ReleaseVoice(CSalVoice*) { ++g_release; }
static int g_calls; static unsigned int g_mode;
static void __stdcall Heard(void*, unsigned int mode, unsigned int data) { if (data == 77) { ++g_calls; g_mode = mode; } }
void CCodaSource::SetPlayCallback(void (__stdcall *pfn)(void*, unsigned int, unsigned int), unsigned int nData) { m_pfnPlayCallback = pfn; m_PlayCallbackData = nData; }
static void __stdcall Mix(void*, const _CBUFFERDESC*, int) { }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    source->SetPlayCallback(Heard, 77);
    unsigned int& status = At<unsigned int>(memory, 0x10); At<void*>(&CODA, 4) = memory; status = 2;
    source->SetPreMixCallback(Mix); int ok = At<void (__stdcall*)(void*, const _CBUFFERDESC*, int)>(memory, 0xec) == Mix && status == 2 && g_calls == 0;
    status = 0x202; source->SetPreMixCallback(0); ok &= At<void*>(memory, 0xec) == 0 && status == 2 && g_dec == 0 && g_calls == 1 && g_mode == 2;
    status = 0x208; source->SetPreMixCallback(0); ok &= status == 8 && g_dec == 1 && g_calls == 2;
    if (!ok) { printf("00c43890_TEST FAIL\n"); return 1; }
    printf("00c43890_TEST PASS\n"); return 0;
}
