// CCodaSource::CanAcquireVoice on the row's own source: hardware when it covers caps and format, else software; error -14 for a remote buffer without caps.
#include <stdio.h>
#include "../src/compiled/00/c4/CAudioObject_CanAcquireVoice_00c43390.cpp"
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaContext CODA; static int g_error;
void CCodaContext::SetError(int error) { g_error = error; }
CCodaObjectBase::~CCodaObjectBase() { }
extern "C" void __cdecl CodaFree(void*) { }
const _CBUFFERDESC& CSalBufferBase::GetDesc() const { return m_Desc; }
int main()
{
    static double memory[80], sound[20]; CCodaSource* source = (CCodaSource*)memory; const CSalBuffer* buffer = (const CSalBuffer*)sound;
    unsigned int& format = At<unsigned int>(sound, 0x10); unsigned int& status = At<unsigned int>(sound, 0x2c); unsigned int& caps = At<unsigned int>(memory, 0x0c);
    _CVOICECAPS hw = { 0, 2, 3, 1, 0, 0 }, sw = { 0, 0, 0, 0, 0, 0 }; caps = 1; format = 1;
    int ok = source->CanAcquireVoice(0, 0, hw, sw) && source->CanAcquireVoice(buffer, 0, hw, sw);
    format = 2; ok &= !source->CanAcquireVoice(buffer, 0, hw, sw);              // the format is not in hardware, no software voice
    sw.nFreeVoices = 1; ok &= source->CanAcquireVoice(buffer, 0, hw, sw);
    format = 1; sw.nFreeVoices = 0; ok &= !source->CanAcquireVoice(buffer, 8, hw, sw) && source->CanAcquireVoice(buffer, 0x18, hw, sw);
    status = 4; ok &= source->CanAcquireVoice(buffer, 8, hw, sw);               // remote
    hw.nFreeVoices = 0; sw.nFreeVoices = 1; ok &= !source->CanAcquireVoice(buffer, 0, hw, sw) && g_error == 0;
    status = 0; ok &= source->CanAcquireVoice(buffer, 0, hw, sw);
    status = 4; caps = 4; ok &= !source->CanAcquireVoice(buffer, 0, hw, sw) && g_error == -14;
    if (!ok) { printf("00c43390_TEST FAIL\n"); return 1; }
    printf("00c43390_TEST PASS\n"); return 0;
}
