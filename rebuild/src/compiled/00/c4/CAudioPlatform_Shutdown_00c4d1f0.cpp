// CAudioPlatform::Shutdown() -- empty the platform layer's four voice pools, restore the global audio configuration record from its defaults and forget the global audio master
// Leaf: ?Shutdown@CAudioPlatform@@UAEXXZ
// Vendor naming wave V1 (one address, one name): 0x00C3C930 ?Clear@CNodePool@@QAEXXZ (was ?Clear@CVoicePool@@QAEXXZ)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D1F0, length 66 bytes (+ int3 padding); plain `ret`; slot 3 of the
// platform layer's vtable 0x012B5B80, also called directly by its destructor 0x00C3E2A0 (landed as
// "CTCFishingSpot_00c3e2a0::~CTCFishingSpot_00c3e2a0", a propagated label; there it is "Cleanup").
// Callees: CCodaObjectList::Release 0x00C3C930 (GameCODA SDK name since CX1_CODALIST_1; was the stand-in CNodePool::Clear) on the pools at +4, +0x18, +0x2c (AcquireVoiceA 0x00C4D520) and +0x40
// (AcquireVoiceB 0x00C4D5F0).
// Globals: the 0xa0-byte configuration record 0x0139C988 and its defaults 0x012B5AD8 (the same pair the landed
// CreateMasterObject 0x00C4D340 restores on failure), the audio master pointer 0x0143BC2C.
// The catalog label "SetCurrentInterpolateInfo" is propagated; descriptive name (libpk, no PDB/RTTI).
// Shape: the record copy is a struct assignment (`mov ecx,28h ; rep movsd`); the master pointer store follows it.
// CX1_CODALISTCD_1 (moved from CX1_CODALIST_1 by the regroup): the pools are the shared engine/CCodaContext.h CCodaObjectList (opt-in FABLE_RETAIL_CCODAOBJECTLIST_API): the pool
//   calls take their GameCODA SDK names (byte-identical ObjectList.obj members), so this row binds them without casts.
//   The configuration record is the shared engine/CodaCaps.h g_SalCaps (0x0139C988, the bound SDK spelling; was the row-local
//   ?g_audioConfig@@3USAudioConfig@@A) and its defaults SAL_DefaultCaps (0x012B5AD8; GameCODA SDK 2.10 CODAApi.lib SalContext.obj
//   relocation ?SAL_DefaultCaps@@3U_CCAPS@@B in ~CSalContext's copy of this body; was ?k_defaultAudioConfig@@3USAudioConfig@@B), both
//   _CCAPS (0xa0 bytes: the same `mov ecx,28h ; rep movsd`). The master pointer keeps ?g_pAudioMaster@@3PAUCAudioMaster@@A for this kit;
//   CX1_CODASALVT_1, which ports this row onto engine/CSalPlatform.h as CSalContext::Release, takes the bound SDK spelling ?g_pSal.
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CCodaContext.h"

struct CSoundDesc;

struct CPooledVoice {                               // a recyclable voice (landed CPooledNode_00c3c930 shape)
    virtual ~CPooledVoice();                        // slot 0 (deleting destructor)
    virtual long Init(CSoundDesc* desc);            // slot 1
    CPooledVoice* m_pPrev;                          // +0x04
    CPooledVoice* m_pNext;                          // +0x08
};


#define FABLE_RETAIL_SAL_DEFAULTCAPS
#include "engine/CodaCaps.h"   // g_SalCaps, SAL_DefaultCaps

struct CAudioMaster;
extern CAudioMaster* g_pAudioMaster;                // 0x0143BC2C

struct CAudioPlatform {                             // vtable 0x012B5B80 (the base; slots 6 and 7 return 0 there)
    virtual ~CAudioPlatform();                      // slot 0
    virtual void v04();
    virtual void v08();
    virtual void Shutdown();                        // slot 3
    virtual void v10();
    virtual void v14();
    virtual CPooledVoice* CreateVoiceA();           // slot 6 (+0x18)
    virtual CPooledVoice* CreateVoiceB();           // slot 7 (+0x1c)
    CCodaObjectList m_pool04;                      // +0x04
    CCodaObjectList m_pool18;                      // +0x18
    CCodaObjectList m_poolA;                       // +0x2c
    CCodaObjectList m_poolB;                       // +0x40
    long AcquireVoiceA(CSoundDesc* desc, CPooledVoice** out);
    long AcquireVoiceB(CSoundDesc* desc, CPooledVoice** out);
};

void CAudioPlatform::Shutdown()
{
    m_pool04.Release();
    m_pool18.Release();
    m_poolA.Release();
    m_poolB.Release();
    g_SalCaps = SAL_DefaultCaps;
    g_pAudioMaster = 0;
}