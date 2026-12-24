// CCodaSource::SetLevel on the row's own source: level and gain go together, an equal level changes nothing.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_SetMillibels_00c42fb0.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    source->SetLevel(0); int ok = update == 0;
    source->SetLevel(-2000); float gain = At<float>(memory, 0x18); ok &= update == 2 && At<int>(memory, 0x1c) == -2000 && gain > 0.0999f && gain < 0.1001f;
    source->SetLevel(-10000); ok &= At<float>(memory, 0x18) == 0.0f;
    source->SetLevel(0); ok &= At<float>(memory, 0x18) == 1.0f;
    if (!ok) { printf("00c42fb0_TEST FAIL\n"); return 1; }
    printf("00c42fb0_TEST PASS\n"); return 0;
}
