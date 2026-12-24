// 0x01215310 is the unwind code of CCodaSource::Create 0x00C42DD0. The test runs the parent on its own source: the reset members, the play callback of the context, and the EAX record and buffer with their failures.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/c4/CAudioObject_Open_00c42dd0.cpp"
#undef private
#undef protected
template <class V> static V& At(void* object, int offset) { return *(V*)((char*)object + offset); }
CCodaContext CODA;
static void FABLE_STDCALL Callback(void*, unsigned int, unsigned int) { }
static double g_eax[40], g_blocks[2][160]; static int g_block, g_fail, g_canCreate; static void* g_listener;
void CCodaContext::GetPlayCallback(void (FABLE_STDCALL **callback)(void*, unsigned int, unsigned int), unsigned int* data) { *callback = Callback; *data = 6; }
CCodaEAX* CCodaContext::CreateEAX() { if (g_canCreate) m_EAX = (CCodaEAX*)g_eax; return m_EAX; }
extern "C" void* __cdecl CodaMalloc(unsigned int size) { if (g_block == g_fail) return 0; memset(g_blocks[g_block], 0x55, size); return g_blocks[g_block++]; }
extern "C" void __cdecl CodaFree(void*) { }
CEAXBuffer::CEAXBuffer(CEAXListener* listener, long, long, EAXVERSION, _CHANGES**) { g_listener = listener; }
CEAXBuffer::~CEAXBuffer() { }
CCodaObjectBase::~CCodaObjectBase() { }
int main()
{
    static double memory[80]; memset(memory, 0x55, sizeof(memory)); CCodaSource* source = (CCodaSource*)memory;
    static int listener; At<void*>(g_eax, 0xe4) = &listener; g_fail = -1;
    int ok = source->CCodaSource::Create(0x80);
    ok &= source->m_ffCaps == 0x80 && source->m_ffStatus == 0x100000 && source->m_pVoice == 0 && source->m_pBuffer == 0 && source->m_cbPlayCursor == 0;
    ok &= source->m_Params.fGain == 1.0f && source->m_Params.fPitch == 1.0f && source->m_Params.iLevel == 0 && source->m_Params.pMultiLFO == 0;
    ok &= source->m_pfnPlayCallback == Callback && source->m_PlayCallbackData == 6 && source->m_pfnQueueCallback == 0 && source->m_pfnPreMixCallback == 0;
    ok &= source->m_cbMaxBufferSize == 0x55555555 && g_block == 0;
    ok &= !source->CCodaSource::Create(0x2000) && source->m_ffStatus == 0x120000;                    // no EAX context
    g_canCreate = 1; g_fail = 0; ok &= !source->CCodaSource::Create(0x2000) && source->m_pEAXSource == 0;
    g_fail = 1; ok &= !source->CCodaSource::Create(0x2000) && source->m_pEAXBuffer == 0;
    g_fail = -1; g_block = 0; ok &= source->CCodaSource::Create(0x2080);
    ok &= (void*)source->m_pEAXSource == (void*)g_blocks[0] && (void*)source->m_pEAXBuffer == (void*)g_blocks[1] && g_listener == &listener;
    ok &= source->m_pEAXSource->lpEAXBuffer == source->m_pEAXBuffer && source->m_pEAXSource->CODA_hSource == source && source->m_pEAXSource->pNext == 0;
    if (!ok) { printf("01215310_TEST FAIL\n"); return 1; }
    printf("01215310_TEST PASS\n"); return 0;
}
