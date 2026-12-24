// CCodaSource::SetPlayCallback(pfnCallback, nData) -- set the function that hears of each change of the play state
// Leaf: ?SetPlayCallback@CCodaSource@@QAEXP6GXPAXII@ZI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C43330, 23 bytes, thiscall `ret 8`. Only caller: the call at 0x00C35CFE (no row yet).
// Name: GameCODA SDK 2.10, CODAApi.lib CodaSource.obj (one source, descriptive_names line): 23 bytes in the SDK too.
#define FABLE_RETAIL_CCODASOURCE_PLAYBACK
#include "engine/CCodaSource.h"

void CCodaSource::SetPlayCallback(void (FABLE_STDCALL *pfnCallback)(void*, unsigned int, unsigned int), unsigned int nData)
{
    m_pfnPlayCallback = pfnCallback;
    m_PlayCallbackData = nData;
}
