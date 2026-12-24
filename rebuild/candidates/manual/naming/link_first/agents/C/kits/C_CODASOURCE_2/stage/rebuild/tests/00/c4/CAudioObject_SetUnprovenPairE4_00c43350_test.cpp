// CCodaSource::SetBufferCallback on the row's own source: the function and the size are stored.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_SetUnprovenPairE4_00c43350.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
static void __stdcall Fill(void*, void*, const _CBUFFERDESC*, void**) { }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    source->SetBufferCallback(Fill, 4096);
    int ok = At<void (__stdcall*)(void*, void*, const _CBUFFERDESC*, void**)>(memory, 0xe4) == Fill && At<unsigned int>(memory, 0xe8) == 4096 && update == 0;
    if (!ok) { printf("00c43350_TEST FAIL\n"); return 1; }
    printf("00c43350_TEST PASS\n"); return 0;
}
