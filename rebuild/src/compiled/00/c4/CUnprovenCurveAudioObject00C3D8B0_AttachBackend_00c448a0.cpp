// CCoda2DSource::AllocateVoice(pBuffer, ppVoice) -- CCodaSource::AllocateVoice with the 2D voice records of g_SalCaps
// Leaf: ?AllocateVoice@CCoda2DSource@@MAEHPBVCSalBuffer@@PAPAVCSalVoice@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C448A0, 35 bytes, thiscall `ret 8`; slot 8 of the CCoda2DSource vftable 0x012B7B88.
// Name: GameCODA SDK 2.10, CODAApi.lib Coda2DSource.obj ?AllocateVoice@CCoda2DSource@@MAEPAVCSalVoice@@PBVCSalBuffer@@@Z (one source, descriptive_names
//   line). The native fork returns the error and has the second parameter, as slot 8 of engine/CCodaSource.h.
// Callee: CCodaSource::AllocateVoice 0x00C43B30. Data: g_SalCaps 0x0139C988: HW2DVoice +0x00, SW2DVoice +0x30, ffSystem +0x74.
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE
#define FABLE_RETAIL_CCODA2DSOURCE_ALLOCATEVOICE
#include "engine/CCoda2DSource.h"
#include "engine/CodaCaps.h"

int CCoda2DSource::AllocateVoice(const CSalBuffer* pBuffer, CSalVoice** ppVoice)
{
    return CCodaSource::AllocateVoice(pBuffer, g_SalCaps.ffSystem, g_SalCaps.HW2DVoice, g_SalCaps.SW2DVoice, ppVoice);
}
