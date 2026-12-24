// CCodaSource::Play on the row's own source: start, resume, loop flag, and the error of the voice.
#include <stdio.h>
#include "../src/compiled/00/c4/CDrawAutoPickups_OnVisibilityChange_00c43fd0.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
static int g_calls; static unsigned int g_mode;
static void __stdcall Heard(void*, unsigned int mode, unsigned int data) { if (data == 77) { ++g_calls; g_mode = mode; } }
void CCodaSource::SetPlayCallback(void (__stdcall *pfn)(void*, unsigned int, unsigned int), unsigned int nData) { m_pfnPlayCallback = pfn; m_PlayCallbackData = nData; }
static int g_error, g_asked;
int CCodaSource::AllocateVoice() { ++g_asked; return g_error; }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    source->SetPlayCallback(Heard, 77);
    unsigned int& status = At<unsigned int>(memory, 0x10); static int voice;
    g_error = -7; int ok = source->Play(false) == -7 && status == 0 && g_calls == 0;
    g_error = 0; ok &= source->Play(false) == 0 && status == 1 && g_calls == 1 && g_mode == 1 && g_asked == 2 && update == 0;
    ok &= source->Play(true) == 0 && status == 0x101 && g_calls == 2 && update == 1;
    status = 8; ok &= source->Play(false) == 0 && status == 0x10 && g_calls == 3 && g_mode == 0x10;
    status = 0x100; update = 0; At<void*>(memory, 0x50) = &voice; ok &= source->Play(false) == 0 && status == 1 && g_calls == 5 && g_asked == 2 && update == 0;
    if (!ok) { printf("00c43fd0_TEST FAIL\n"); return 1; }
    printf("00c43fd0_TEST PASS\n"); return 0;
}
