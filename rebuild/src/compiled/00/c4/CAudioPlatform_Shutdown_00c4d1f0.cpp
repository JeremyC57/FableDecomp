// CSalContext::Release() -- empty the SAL context's four voice lists, restore the global capability record from the SDK defaults and
//   forget the global SAL platform
// Leaf: ?Release@CSalContext@@MAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D1F0, length 66 bytes (+ int3 padding); plain `ret`; slot 3 of the CSalContext vftable
//   0x012B5B80, also called directly by ~CSalContext 0x00C3E2A0 and CSalPlatform::Release 0x00C3E580.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalContext.obj ?Release@CSalContext@@MAEXXZ
//   (strong / nodup, 66 bytes, the same calls and stores; protected virtual: M). Was ?Shutdown@CAudioPlatform@@UAEXXZ (and, from
//   0x00C3E580, ?Cleanup@CScriptDefinitionManager@@QAEXXZ).
// Callees: CCodaObjectList::Release 0x00C3C930 on m_Hw2DVoices (+4), m_Hw3DVoices (+0x18), m_Sw2DVoices (+0x2C), m_Sw3DVoices (+0x40).
// Globals: g_SalCaps (0x0139C988) = SAL_DefaultCaps (0x012B5AD8), a struct assignment (`mov ecx,28h ; rep movsd`); g_pSal (0x0143BC2C)
//   = 0: the bound SDK spelling ?g_pSal@@3PAVCSalPlatform@@A (0x00C5ACB0 binds it; SDK relocation in this body), was the row-local
//   ?g_pAudioMaster@@3PAUCAudioMaster@@A.
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#include "engine/CSalPlatform.h"
#define FABLE_RETAIL_SAL_DEFAULTCAPS
#include "engine/CodaCaps.h"   // g_SalCaps, SAL_DefaultCaps

void CSalContext::Release()
{
    m_Hw2DVoices.Release();
    m_Hw3DVoices.Release();
    m_Sw2DVoices.Release();
    m_Sw3DVoices.Release();
    g_SalCaps = SAL_DefaultCaps;
    g_pSal = 0;
}
