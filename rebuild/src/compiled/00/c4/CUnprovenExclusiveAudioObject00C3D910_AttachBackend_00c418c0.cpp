// CCoda3DSource::AllocateVoice(pBuffer, ppVoice) -- CCodaSource::AllocateVoice with the 3D voice records of g_SalCaps
// Leaf: ?AllocateVoice@CCoda3DSource@@MAEHPBVCSalBuffer@@PAPAVCSalVoice@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C418C0, 35 bytes, thiscall `ret 8`; slot 8 of the CCoda3DSource vftable 0x012B5AB0.
// Name: GameCODA SDK 2.10, CODAApi.lib Coda3DSource.obj ?AllocateVoice@CCoda3DSource@@MAEPAVCSalVoice@@PBVCSalBuffer@@@Z (one source, descriptive_names
//   line). The native fork returns the error and has the second parameter, as slot 8 of engine/CCodaSource.h.
// Callee: CCodaSource::AllocateVoice 0x00C43B30. Data: g_SalCaps 0x0139C988: HW3DVoice +0x18, SW3DVoice +0x48, ffSystem +0x74.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODASOURCE_EAX
#define FABLE_RETAIL_CCODASOURCE_ALLOCATEVOICE
#define FABLE_RETAIL_CCODA3DSOURCE_ALLOCATEVOICE
#include "engine/CCoda3DSource.h"
#include "engine/CodaCaps.h"

int CCoda3DSource::AllocateVoice(const CSalBuffer* pBuffer, CSalVoice** ppVoice)
{
    return CCodaSource::AllocateVoice(pBuffer, g_SalCaps.ffSystem, g_SalCaps.HW3DVoice, g_SalCaps.SW3DVoice, ppVoice);
}
