// CCodaContext::GetPlayCallback on the row's own source: the two members go out unchanged, the callback first.
#include <stdio.h>
#include "../src/compiled/00/c3/CVtable012B5870_GetPair80_00c3d2d0.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
static void FABLE_STDCALL Callback(void*, unsigned int, unsigned int) { }
int main()
{
    static double memory[40]; CCodaContext* context = (CCodaContext*)memory;
    typedef void (FABLE_STDCALL *PLAYCALLBACK)(void*, unsigned int, unsigned int);
    At<PLAYCALLBACK>(memory, 0x80) = Callback; At<unsigned int>(memory, 0x84) = 480; At<unsigned int>(memory, 0x88) = 77;
    PLAYCALLBACK callback = 0; unsigned int data = 0;
    context->GetPlayCallback(&callback, &data);
    int ok = callback == Callback && data == 480;
    ok &= At<PLAYCALLBACK>(memory, 0x80) == Callback && At<unsigned int>(memory, 0x84) == 480 && At<unsigned int>(memory, 0x88) == 77;
    if (!ok) { printf("00c3d2d0_TEST FAIL\n"); return 1; }
    printf("00c3d2d0_TEST PASS\n"); return 0;
}
