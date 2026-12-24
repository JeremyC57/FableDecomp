// CCodaSource::SetLevelEnvelope on the row's own source: the record is copied, compared and removed.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_SetFilterParams_00c43000.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    _CLEVELENVELOPE in; for (int i = 0; i < 6; ++i) At<float>(&in, 4 * i) = i + 1.0f;
    source->SetLevelEnvelope(0); int ok = update == 0;                                  // nothing to remove
    source->SetLevelEnvelope(&in); ok &= update == 8 && At<char*>(memory, 0x2c) == (char*)memory + 0x7c && At<float>(memory, 0x7c + 4 * 5) == 6.0f;
    update = 0; source->SetLevelEnvelope(&in); ok &= update == 0;                       // the same record
    At<float>(&in, 4 * 5) = 9.0f; source->SetLevelEnvelope(&in); ok &= update == 8 && At<float>(memory, 0x7c + 4 * 5) == 9.0f;
    update = 0; source->SetLevelEnvelope(0); ok &= update == 8 && At<char*>(memory, 0x2c) == 0;
    if (!ok) { printf("00c43000_TEST FAIL\n"); return 1; }
    printf("00c43000_TEST PASS\n"); return 0;
}
