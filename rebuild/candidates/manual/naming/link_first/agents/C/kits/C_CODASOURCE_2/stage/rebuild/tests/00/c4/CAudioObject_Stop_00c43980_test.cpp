// CCodaSource::Stop on the row's own source: the voice is asked first, then the state changes.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_Stop_00c43980.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
CCodaContext CODA; static int g_dec, g_inc, g_release;
void CSalPlatform::DecPlayingVoices(const CSalVoice*) { ++g_dec; }
void CSalContext::ReleaseVoice(CSalVoice*) { ++g_release; }
static int g_calls; static unsigned int g_mode;
static void __stdcall Heard(void*, unsigned int mode, unsigned int data) { if (data == 77) { ++g_calls; g_mode = mode; } }
void CCodaSource::SetPlayCallback(void (__stdcall *pfn)(void*, unsigned int, unsigned int), unsigned int nData) { m_pfnPlayCallback = pfn; m_PlayCallbackData = nData; }
static int g_slot; static __int64 g_time; static unsigned int g_result;
struct Voice {
    virtual void s00() { } virtual void s01() { } virtual void s02() { } virtual void s03() { } virtual void s04() { } virtual void s05() { } virtual void s06() { }
    virtual unsigned int s07(void*) { g_slot = 7; return g_result; }
    virtual unsigned int s08(void*, __int64 t) { g_slot = 8; g_time = t; return g_result; }
    virtual unsigned int s09(void*, __int64 t) { g_slot = 9; g_time = t; return g_result; }
    virtual unsigned int s10(__int64 t) { g_slot = 10; g_time = t; return g_result; }
    virtual bool s11(__int64 t) { g_slot = 11; g_time = t; return g_result != 0; }
    virtual void s12(__int64 t) { g_slot = 12; g_time = t; }
};
static int g_set = -1;
void CCodaSource::SetPlayMode(unsigned int mode) { g_set = mode; }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    source->SetPlayCallback(Heard, 77);
    static Voice voice; At<void*>(memory, 0x50) = &voice; unsigned int& status = At<unsigned int>(memory, 0x10);
    At<void*>(&CODA, 4) = memory; status = 2; source->Stop(9); int ok = g_slot == 11 && g_time == 9 && status == 2 && g_calls == 0;
    g_result = 1; source->Stop(9); ok &= status == 8 && g_dec == 1 && g_calls == 1 && g_mode == 8;
    source->Stop(9); ok &= status == 8 && g_calls == 1;
    status = 0x202; source->Stop(9); ok &= status == 0x208 && g_dec == 1 && g_calls == 2 && g_set == -1;
    status = 1; source->Stop(9); ok &= status == 1 && g_set == 0 && g_calls == 2;
    if (!ok) { printf("00c43980_TEST FAIL\n"); return 1; }
    printf("00c43980_TEST PASS\n"); return 0;
}
