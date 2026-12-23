// CSalContext::Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform, CSalPlatform** ppPlatform) -- allocate and create the platform object; on success set the headroom, on failure restore the default capabilities and delete it
// Leaf: ?Create@CSalContext@@SAHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@PAPAVCSalPlatform@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D340, 245 bytes, EH-framed (the allocation; unwind funclet 0x012160A0 calls
//   ??3CCodaObjectBase@@SAXPAX@Z 0x00C33100). Its caller is CCodaContext::Create 0x00C3DFD0, under the same name.
// Name: GameCODA 2.10 SDK CODAApi.lib, SalContext.obj ?Create@CSalContext@@SAHPBU_CRESOURCEDESC@@PBUCPLATFORMDESC@@PAPAVCSalPlatform@@@Z: the same calls and
//   variables in the same order (one source). The game's library deletes the platform when its Create fails, the SDK's does not.
// Callees: CodaMalloc 0x00C3C360, CSalPlatform::CSalPlatform 0x00C3E520, CSalPlatform::Create 0x00C3FD20.
// Data: g_pSal 0x0143BC2C, g_SalCaps 0x0139C988, SAL_DefaultCaps 0x012B5AD8.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALPLATFORM_CREATE
#define FABLE_RETAIL_CSALPLATFORM_SETHEADROOM
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALHW_ALL_SLOTS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_SAL_DEFAULTCAPS
#include "engine/CSalPlatform.h"
#include "engine/CodaCaps.h"

int CSalContext::Create(const CRESOURCEDESC* pResources, const CPLATFORMDESC* pPlatform, CSalPlatform** ppPlatform)
{
    CSalPlatform* platform = new CSalPlatform;
    if (!platform)
        return -5;
    g_pSal = platform;
    int result = platform->Create(pResources, pPlatform);
    if (result == 0) {
        *ppPlatform = platform;
        platform->SetHeadroom(1);
    } else {
        g_SalCaps = SAL_DefaultCaps;
        delete platform;
    }
    return result;
}
