// CCodaSource::SetPlayMode on the row's own source: voices are counted and released by the old and the new state, the callback hears the new one.
#include <stdio.h>
#define private public                 // the function is private
#include "../src/compiled/00/c4/CAudioObject_SetState_00c43570.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
CCodaContext CODA; static int g_dec, g_inc, g_release;
void CSalPlatform::DecPlayingVoices(const CSalVoice*) { ++g_dec; }
void CSalContext::ReleaseVoice(CSalVoice*) { ++g_release; }
void CSalPlatform::IncPlayingVoices(const CSalVoice*) { ++g_inc; }
static int g_calls; static unsigned int g_mode;
static void __stdcall Heard(void*, unsigned int mode, unsigned int data) { if (data == 77) { ++g_calls; g_mode = mode; } }
void CCodaSource::SetPlayCallback(void (__stdcall *pfn)(void*, unsigned int, unsigned int), unsigned int nData) { m_pfnPlayCallback = pfn; m_PlayCallbackData = nData; }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    source->SetPlayCallback(Heard, 77);
    unsigned int& status = At<unsigned int>(memory, 0x10); static int voice; At<void*>(memory, 0x50) = &voice; At<void*>(&CODA, 4) = memory;
    source->SetPlayMode(0); int ok = g_calls == 0;
    source->SetPlayMode(2); ok &= g_inc == 1 && status == 2 && g_calls == 1 && g_mode == 2;
    source->SetPlayMode(8); ok &= g_dec == 1 && status == 8;
    source->SetPlayMode(2); status |= 0x100; source->SetPlayMode(0); ok &= g_dec == 2 && g_release == 1 && status == 0 && At<void*>(memory, 0x50) == 0;
    status = 0x20002; source->SetPlayMode(0); ok &= g_dec == 3 && g_release == 1 && status == 0x20000;        // the source owns the voice
    status = 0x202; source->SetPlayMode(8); ok &= g_dec == 3 && status == 0x208 && g_mode == 0x208;           // mixing
    if (!ok) { printf("00c43570_TEST FAIL\n"); return 1; }
    printf("00c43570_TEST PASS\n"); return 0;
}
