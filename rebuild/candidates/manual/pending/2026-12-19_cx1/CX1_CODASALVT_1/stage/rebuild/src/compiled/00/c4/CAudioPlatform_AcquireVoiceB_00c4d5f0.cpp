// CSalContext::AllocateSw3DVoice(const CCodaSource*, CSalVoice**) -- the native fork's inline form of AllocateVoice for the software 3D
//   list: a preallocated voice while SW3DVoice.nFreeVoices > 0 (nSWFreeVoices counted down too), else CreateSw3DVoice (slot 7)
// Leaf: ?AllocateSw3DVoice@CSalContext@@QAEHPBVCCodaSource@@PAPAVCSalVoice@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D5F0, `ret 8`.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalContext.obj (strong, 210 bytes; the
//   native body differs; 0x00C41060 already binds this spelling). Was ?AcquireVoiceB@CAudioPlatform@@QAEJPAUCSoundDesc@@PAPAUCPooledVoice@@@Z on a row-local model; the caps
//   record is g_SalCaps (0x0139C988, was the row-local ?g_audioConfig@@3USAudioConfig@@A, retired here).
// Shape: retail takes the list's address first (`lea edi,[ecx+2Ch]` before the test), hence the local reference.
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_CSALCONTEXT_ALLOCATE
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"
#include "engine/CodaCaps.h"

int CSalContext::AllocateSw3DVoice(const CCodaSource* pSource, CSalVoice** ppVoice)
{
    CCodaObjectList& voices = m_Sw3DVoices;
    CSalVoice* pVoice;
    int result;
    if (g_SalCaps.SW3DVoice.nFreeVoices > 0) {
        pVoice = static_cast<CSalVoice*>(voices.GetFree());
        result = pVoice->Create(pSource);
        if (result == 0) {
            voices.RemoveFree();
            voices.Add(pVoice);
            --g_SalCaps.SW3DVoice.nFreeVoices;
            if (g_SalCaps.nSWFreeVoices > 0)
                --g_SalCaps.nSWFreeVoices;
        } else {
            pVoice = 0;
        }
    } else {
        pVoice = CreateSw3DVoice();
        if (!pVoice) {
            result = -5;                    // C_ERR_OUTOFMEMORY (GameCODA 2.10 CODA.h)
        } else {
            result = pVoice->Create(pSource);
            if (result == 0) {
                voices.Add(pVoice);
            } else {
                delete pVoice;
                pVoice = 0;
            }
        }
    }
    *ppVoice = pVoice;
    return result;
}
