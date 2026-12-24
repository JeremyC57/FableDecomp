// CCodaSource::SetBufferCallback(pfnCallback, cbMaxBufferSize) -- set the function that supplies the data, and the largest size it is asked for
// Leaf: ?SetBufferCallback@CCodaSource@@QAEXP6GXPAX0PBU_CBUFFERDESC@@PAPAX@ZI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43350, 23 bytes, thiscall `ret 8`. Only caller: the call at 0x00C35BFE (no row yet).
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line): 23 bytes in the SDK too.
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"

void CCodaSource::SetBufferCallback(void (FABLE_STDCALL *pfnCallback)(void*, void*, const _CBUFFERDESC*, void**), unsigned int cbMaxBufferSize)
{
    m_pfnBufferCallback = pfnCallback;
    m_cbMaxBufferSize = cbMaxBufferSize;
}
