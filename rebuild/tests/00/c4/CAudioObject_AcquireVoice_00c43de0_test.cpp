// CCodaSource::AllocateVoice on the row's own source: slot 8 gets the buffer, or the buffer that the queue plays, and the place of the voice.
#include <stdio.h>
#define private public                 // the function is private
#include "../src/compiled/00/c4/CAudioObject_AcquireVoice_00c43de0.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
static void* g_buffer; static void** g_voice;
struct Slots {
    virtual void s00() { } virtual void s01() { } virtual void s02() { } virtual void s03() { } virtual void s04() { } virtual void s05() { } virtual void s06() { } virtual void s07() { }
    virtual int s08(void* buffer, void** voice) { g_buffer = buffer; g_voice = voice; return -5; }
};
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    static Slots slots; static int a, b; void* queue[2]; queue[0] = &a; queue[1] = &b; At<void*>(memory, 0) = At<void*>(&slots, 0);
    int ok = source->AllocateVoice() == -5 && g_buffer == 0 && g_voice == &At<void*>(memory, 0x50);
    At<void**>(memory, 0x54) = queue; At<unsigned int>(memory, 0x5c) = 2; At<unsigned int>(memory, 0x64) = 1; source->AllocateVoice(); ok &= g_buffer == &b;
    At<void*>(memory, 0x78) = &a; source->AllocateVoice(); ok &= g_buffer == &a;
    if (!ok) { printf("00c43de0_TEST FAIL\n"); return 1; }
    printf("00c43de0_TEST PASS\n"); return 0;
}
