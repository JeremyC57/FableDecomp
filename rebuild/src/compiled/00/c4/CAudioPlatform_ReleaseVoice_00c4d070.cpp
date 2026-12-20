// CSalContext::ReleaseVoice(CSalVoice* pVoice) -- give a finished GameCODA voice back to its context: release it; if it is still created
//   leave it alone; otherwise pick its list and caps by kind (software 2D / 3D, hardware 2D / 3D; the hardware pair may share one list),
//   recycle it onto the list's free chain while the kind has a voice budget (one more free voice, and one more in the global free count
//   while that is positive), else unlink and delete it; mirror the list and the free count into the hardware twin when the lists are shared
// Leaf: ?ReleaseVoice@CSalContext@@QAEXPAVCSalVoice@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4D070, 328 bytes, thiscall `ret 4`; 0xC-byte frame (the twin list, the twin caps, the free counter).
// Name: GameCODA SDK 2.10 CODAApi.lib SalContext.obj ?ReleaseVoice@CSalContext@@QAEXPAVCSalVoice@@@Z (313 bytes), public non-virtual
//   member in the SDK CodeView method list of CSalContext. One source (the PDBs hold no GameCODA name), descriptive line. Retail is
//   Fable's native GameCODA fork: the SDK body plus an IsCreated early exit after Release (15 bytes) and the retail CSalVoice slot
//   order (engine/CSalVoice.h FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER). Its callers (CCodaSource::SetNotPlaying 0x00C436C0,
//   CreateQueue 0x00C43EC0, Release 0x00C44170, AllocateVoice 0x00C43B30, SetBuffer 0x00C43E20, 0x00C43570) reach it through
//   CODA.m_pSal (0x0143BB5C), as the SDK's CCodaSource sites do. Was the descriptive ?ReleaseVoice@CAudioPlatform@@QAEXPAVCCodaVoice@@@Z.
// Model: engine/CSalPlatform.h CSalContext (four CCodaObjectList voice lists +0x04 / +0x18 / +0x2C / +0x40), engine/CCodaContext.h
//   CCodaObjectList (Remove / AddFree, CX1_CODALIST_1; the SDK inline operator== under FABLE_RETAIL_CCODAOBJECTLIST_EQ and the implicit
//   copy assignment), engine/CodaCaps.h g_SalCaps (0x0139C988, the voice caps +0x00 / +0x18 / +0x30 / +0x48, free / all counters
//   +0x84..+0x90).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CCODAOBJECT_LINKS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODAOBJECTLIST_EQ
#define FABLE_RETAIL_CSALCONTEXT_VOICES
#include "engine/CCodaObject.h"
#include "engine/CCodaContext.h"
#include "engine/CSalVoice.h"
#include "engine/CSalPlatform.h"
#include "engine/CodaCaps.h"

void CSalContext::ReleaseVoice(CSalVoice* pVoice)
{
    pVoice->Release();
    if (pVoice->IsCreated())
        return;
    CCodaObjectList* pTwinList = 0;
    _CVOICECAPS* pTwinCaps = 0;
    CCodaObjectList* pList;
    _CVOICECAPS* pCaps;
    int* pFree;
    int* pAll;
    if (pVoice->IsSoftware()) {
        pFree = &g_SalCaps.nSWFreeVoices;
        pAll = &g_SalCaps.nSWAllVoices;
        if (pVoice->Is3D()) {
            pList = &m_Sw3DVoices;
            pCaps = &g_SalCaps.SW3DVoice;
        } else {
            pList = &m_Sw2DVoices;
            pCaps = &g_SalCaps.SW2DVoice;
        }
    } else {
        pFree = &g_SalCaps.nHWFreeVoices;
        pAll = &g_SalCaps.nHWAllVoices;
        if (pVoice->Is3D()) {
            pList = &m_Hw3DVoices;
            pCaps = &g_SalCaps.HW3DVoice;
            if (m_Hw3DVoices == m_Hw2DVoices) {
                pTwinList = &m_Hw2DVoices;
                pTwinCaps = &g_SalCaps.HW2DVoice;
            }
        } else {
            pList = &m_Hw2DVoices;
            pCaps = &g_SalCaps.HW2DVoice;
            if (m_Hw3DVoices == m_Hw2DVoices) {
                pTwinList = &m_Hw3DVoices;
                pTwinCaps = &g_SalCaps.HW3DVoice;
            }
        }
    }
    if (pCaps->nVoices > 0) {
        ++pCaps->nFreeVoices;
        if (*pAll > 0)
            ++*pFree;
        pList->Remove(pVoice);
        pList->AddFree(pVoice);
    } else {
        pList->Remove(pVoice);
        delete pVoice;
    }
    if (pTwinList)
        *pTwinList = *pList;
    if (pTwinCaps)
        pTwinCaps->nFreeVoices = pCaps->nFreeVoices;
}
