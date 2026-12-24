// CCodaSource::SetMultiFuncEnvelope on the row's own source: the record is copied, compared and removed.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_SetEightFloatParams_00c430e0.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    _CMULTIFUNCENVELOPE in; for (int i = 0; i < 8; ++i) At<float>(&in, 4 * i) = i + 1.0f;
    source->SetMultiFuncEnvelope(0); int ok = update == 0;                                  // nothing to remove
    source->SetMultiFuncEnvelope(&in); ok &= update == 0x10 && At<char*>(memory, 0x30) == (char*)memory + 0x94 && At<float>(memory, 0x94 + 4 * 7) == 8.0f;
    update = 0; source->SetMultiFuncEnvelope(&in); ok &= update == 0;                       // the same record
    At<float>(&in, 4 * 7) = 9.0f; source->SetMultiFuncEnvelope(&in); ok &= update == 0x10 && At<float>(memory, 0x94 + 4 * 7) == 9.0f;
    update = 0; source->SetMultiFuncEnvelope(0); ok &= update == 0x10 && At<char*>(memory, 0x30) == 0;
    if (!ok) { printf("00c430e0_TEST FAIL\n"); return 1; }
    printf("00c430e0_TEST PASS\n"); return 0;
}
