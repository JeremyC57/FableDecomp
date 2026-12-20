// CSalContext::AllocateHw2DVoice(const CCodaSource*, CSalVoice**) -- AllocateVoice on the hardware 2D list with the caps counters
//   HW2DVoice.nFreeVoices / nHWFreeVoices; when the 2D and 3D lists are one shared pool (equal chains), the 3D list and counter follow
// Leaf: ?AllocateHw2DVoice@CSalContext@@QAEHPBVCCodaSource@@PAPAVCSalVoice@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D440, 110 bytes, `ret 8`; slot 2 (0x00C3E330) tail-calls it.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalContext.obj (strong, 110 bytes,
//   0 non-relocation differences). Was ?ApplySlotA@CRenderLayerWin32@@QAEJJJ@Z on a row-local model.
// Data: the caps record g_SalCaps (0x0139C988; fields +4, +0x1C, +0x88) in place of three made-up globals ?g_slotStateA@@3JA (0x0139C98C),
//   ?g_slotStateB@@3JA (0x0139C9A4), ?g_sharedSlotState@@3JA (0x0139CA10): spelling and addend change together (DATA_ADDEND.tsv).
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CCODAOBJECTLIST_EQ
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_CSALCONTEXT_ALLOCATE
#include "engine/CSalPlatform.h"
#include "engine/CodaCaps.h"

int CSalContext::AllocateHw2DVoice(const CCodaSource* pSource, CSalVoice** ppVoice)
{
    bool bShared = (m_Hw2DVoices == m_Hw3DVoices);
    int result = AllocateVoice(pSource, m_Hw2DVoices, g_SalCaps.HW2DVoice.nFreeVoices, g_SalCaps.nHWFreeVoices, HW2DVOICE, ppVoice);
    if (result == 0 && bShared) {
        m_Hw3DVoices = m_Hw2DVoices;
        g_SalCaps.HW3DVoice.nFreeVoices = g_SalCaps.HW2DVoice.nFreeVoices;
    }
    return result;
}
