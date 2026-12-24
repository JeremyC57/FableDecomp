// CCodaSource::SetMultiFuncLFO on the row's own source: the record is copied, compared and removed.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_SetFourFloatParams_00c43230.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    _CMULTIFUNCLFO in; for (int i = 0; i < 5; ++i) At<float>(&in, 4 * i) = i + 1.0f;
    source->SetMultiFuncLFO(0); int ok = update == 0;                                  // nothing to remove
    source->SetMultiFuncLFO(&in); ok &= update == 0x40 && At<char*>(memory, 0x38) == (char*)memory + 0xc0 && At<float>(memory, 0xc0 + 4 * 4) == 5.0f;
    update = 0; source->SetMultiFuncLFO(&in); ok &= update == 0;                       // the same record
    At<float>(&in, 4 * 3) = 9.0f; source->SetMultiFuncLFO(&in); ok &= update == 0x40 && At<float>(memory, 0xc0 + 4 * 3) == 9.0f;
    update = 0; source->SetMultiFuncLFO(0); ok &= update == 0x40 && At<char*>(memory, 0x38) == 0;
    if (!ok) { printf("00c43230_TEST FAIL\n"); return 1; }
    printf("00c43230_TEST PASS\n"); return 0;
}
