// CCodaContext::SetHFReference on the row's own source: a new value is stored and marked, the same value changes nothing.
#include <stdio.h>
#include "../src/compiled/00/c3/CVtable012B5870_SetWord88_00c3d2f0.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
int main()
{
    static double memory[40]; CCodaContext* context = (CCodaContext*)memory;
    At<unsigned int>(memory, 0x88) = 7; At<unsigned int>(memory, 0xa4) = 2;
    context->SetHFReference(7);
    int ok = At<unsigned int>(memory, 0x88) == 7 && At<unsigned int>(memory, 0xa4) == 2;
    context->SetHFReference(5000);
    ok &= At<unsigned int>(memory, 0x88) == 5000 && At<unsigned int>(memory, 0xa4) == 0x400002;
    ok &= At<unsigned int>(memory, 0x84) == 0 && At<unsigned int>(memory, 0x8c) == 0;
    if (!ok) { printf("00c3d2f0_TEST FAIL\n"); return 1; }
    printf("00c3d2f0_TEST PASS\n"); return 0;
}
