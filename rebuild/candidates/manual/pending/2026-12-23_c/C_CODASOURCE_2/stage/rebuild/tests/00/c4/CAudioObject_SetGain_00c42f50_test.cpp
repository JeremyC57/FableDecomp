// CCodaSource::SetGain on the row's own source: gain and level go together, an equal gain changes nothing.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_SetGain_00c42f50.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    source->SetGain(1.0f); int ok = update == 2 && At<float>(memory, 0x18) == 1.0f && At<int>(memory, 0x1c) == 0;
    update = 0; source->SetGain(1.0f); ok &= update == 0;
    source->SetGain(0.1f); int level = At<int>(memory, 0x1c); ok &= update == 2 && level <= -1999 && level >= -2001;
    source->SetGain(0.0f); ok &= At<int>(memory, 0x1c) == -10000;
    source->SetGain(0.000001f); ok &= At<int>(memory, 0x1c) == -10000;
    if (!ok) { printf("00c42f50_TEST FAIL\n"); return 1; }
    printf("00c42f50_TEST PASS\n"); return 0;
}
