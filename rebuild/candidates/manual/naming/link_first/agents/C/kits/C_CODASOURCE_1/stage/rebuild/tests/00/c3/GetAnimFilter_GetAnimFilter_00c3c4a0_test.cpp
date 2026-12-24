// CSalBufferBase::GetDesc on the row's own source: the record inside the buffer, not a copy.
#include <stdio.h>
#include "../src/compiled/00/c3/GetAnimFilter_GetAnimFilter_00c3c4a0.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
int main()
{
    static double sound[20]; const CSalBufferBase* buffer = (const CSalBufferBase*)sound; At<unsigned int>(sound, 0x10) = 0x40; At<unsigned int>(sound, 0x14) = 2;
    int ok = (const char*)&buffer->GetDesc() == (const char*)sound + 0x10 && buffer->GetDesc().ffFormat == 0x40 && buffer->GetDesc().nChannels == 2;
    if (!ok) { printf("00c3c4a0_TEST FAIL\n"); return 1; }
    printf("OK_00c3c4a0\n"); return 0;
}
