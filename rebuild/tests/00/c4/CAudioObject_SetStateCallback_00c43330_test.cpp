// CCodaSource::SetPlayCallback on the row's own source: the function and its data word are stored.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_SetStateCallback_00c43330.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
static void __stdcall Heard(void*, unsigned int, unsigned int) { }
int main()
{
    static double memory[80]; CCodaSource* source = (CCodaSource*)memory; unsigned int& update = At<unsigned int>(memory, 0x14);
    source->SetPlayCallback(Heard, 77);
    int ok = At<void (__stdcall*)(void*, unsigned int, unsigned int)>(memory, 0xdc) == Heard && At<unsigned int>(memory, 0xe0) == 77 && update == 0;
    if (!ok) { printf("00c43330_TEST FAIL\n"); return 1; }
    printf("00c43330_TEST PASS\n"); return 0;
}
