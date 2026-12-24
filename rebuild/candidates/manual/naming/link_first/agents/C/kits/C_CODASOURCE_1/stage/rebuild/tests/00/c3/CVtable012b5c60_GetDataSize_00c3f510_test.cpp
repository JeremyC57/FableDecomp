// CSalSwBaseVoice::GetPlayCursor on the row's own source: rows times row size, plus the loop start when the play buffer is not the buffer's own data.
#include <stdio.h>
#include "../src/compiled/00/c3/CVtable012b5c60_GetDataSize_00c3f510.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
static int g_calls;
const _CBUFFERDESC& CSalBufferBase::GetDesc() const { ++g_calls; return m_Desc; }
int main()
{
    static double memory[80], sound[20]; const CSalSwBaseVoice* voice = (const CSalSwBaseVoice*)memory; static char data[4], other[4];
    At<unsigned int>(sound, 0x20) = 100; At<void*>(sound, 0x28) = data;         // cbLoopStart, pvData
    At<void*>(memory, 0xb8) = data; At<unsigned int>(memory, 0xc0) = 16; At<unsigned int>(memory, 0xc8) = 3;
    int ok = voice->CSalSwBaseVoice::GetPlayCursor() == 0 && g_calls == 0;
    At<void*>(memory, 0x0c) = sound; ok &= voice->CSalSwBaseVoice::GetPlayCursor() == 48 && g_calls == 1;
    At<void*>(memory, 0xb8) = other; ok &= voice->CSalSwBaseVoice::GetPlayCursor() == 148 && g_calls == 3;
    if (!ok) { printf("00c3f510_TEST FAIL\n"); return 1; }
    printf("00c3f510_TEST PASS\n"); return 0;
}
