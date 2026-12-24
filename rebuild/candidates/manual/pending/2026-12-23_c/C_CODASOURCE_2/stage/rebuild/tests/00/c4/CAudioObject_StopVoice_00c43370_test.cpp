// CCodaSource::ReleaseEnvelopes on the row's own source: the time goes to slot 12 of the voice.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_StopVoice_00c43370.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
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
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    static Voice voice; At<void*>(memory, 0x50) = &voice; unsigned int& status = At<unsigned int>(memory, 0x10);
    source->ReleaseEnvelopes(((__int64)3 << 32) + 5); int ok = g_slot == 12 && g_time == ((__int64)3 << 32) + 5 && status == 0 && update == 0;
    if (!ok) { printf("00c43370_TEST FAIL\n"); return 1; }
    printf("00c43370_TEST PASS\n"); return 0;
}
