// CCodaSource::SetPitchLFO on the row's own source: the record is copied, compared and removed.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_SetVectorParam_00c431a0.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    _CPITCHLFO in; for (int i = 0; i < 3; ++i) At<float>(&in, 4 * i) = i + 1.0f;
    source->SetPitchLFO(0); int ok = update == 0;                                  // nothing to remove
    source->SetPitchLFO(&in); ok &= update == 0x20 && At<char*>(memory, 0x34) == (char*)memory + 0xb4 && At<float>(memory, 0xb4 + 4 * 2) == 3.0f;
    update = 0; source->SetPitchLFO(&in); ok &= update == 0;                       // the same record
    At<float>(&in, 4 * 2) = 9.0f; source->SetPitchLFO(&in); ok &= update == 0x20 && At<float>(memory, 0xb4 + 4 * 2) == 9.0f;
    update = 0; source->SetPitchLFO(0); ok &= update == 0x20 && At<char*>(memory, 0x34) == 0;
    if (!ok) { printf("00c431a0_TEST FAIL\n"); return 1; }
    printf("00c431a0_TEST PASS\n"); return 0;
}
