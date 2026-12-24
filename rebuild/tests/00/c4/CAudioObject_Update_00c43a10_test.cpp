// CCodaSource::Process on the row's own source: each state asks its slot of the voice, and the new state goes to SetPlayMode.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_Update_00c43a10.cpp"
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
static int g_set = -1, g_flush, g_queue;
void CCodaSource::SetPlayMode(unsigned int mode) { g_set = mode; }
void CCodaSource::FlushQueue() { ++g_flush; }
void CCodaSource::QueueCallback() { ++g_queue; }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    source->SetPlayCallback(Heard, 77);
    static Voice voice; At<void*>(memory, 0x50) = &voice; unsigned int& status = At<unsigned int>(memory, 0x10);
    static int buffer; status = 1; At<void*>(memory, 0x78) = &buffer; g_result = 1; source->Process(9); int ok = g_slot == 7 && g_set == -1 && update == 0;
    At<void*>(memory, 0x78) = 0; source->Process(9); ok &= g_slot == 8 && g_time == 9 && g_set == -1;
    status = 0x10; g_result = 0x10; source->Process(9); ok &= g_slot == 10 && g_set == -1;
    status = 2; g_result = 2; update = 5; source->Process(9); ok &= g_slot == 9 && g_set == -1 && update == 0;
    g_result = 0x202; source->Process(9); ok &= g_set == 0x202 && status == 0x202 && g_calls == 1 && g_mode == 0x202;
    status = 2; g_result = 0; At<unsigned int>(memory, 0x5c) = 2; At<unsigned int>(memory, 0x6c) = 1; source->Process(9); ok &= g_set == 0 && g_flush == 1 && g_queue == 1;
    if (!ok) { printf("00c43a10_TEST FAIL\n"); return 1; }
    printf("00c43a10_TEST PASS\n"); return 0;
}
