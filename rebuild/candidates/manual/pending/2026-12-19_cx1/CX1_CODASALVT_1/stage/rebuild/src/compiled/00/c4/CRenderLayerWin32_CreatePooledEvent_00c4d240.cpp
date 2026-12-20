// CSalContext::AllocateVoice(const CCodaSource*, CCodaObjectList&, int&, int&, SAL_VOICETYPE, CSalVoice**) -- take a preallocated voice
//   from the list's free chain while the caps record says some are left (counting them and the shared pool down), else create one of
//   the requested type through the vftable (slots 4-7); a voice whose Create fails is deleted
// Leaf: ?AllocateVoice@CSalContext@@AAEHPBVCCodaSource@@AAVCCodaObjectList@@AAH2W4SAL_VOICETYPE@@PAPAVCSalVoice@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D240, with its jump table after the code; thiscall, `ret 18h`.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalContext.obj ?AllocateVoice@CSalContext@@...
//   (strong, 268 bytes, private: A; enum SAL_VOICETYPE from the CODAApiDbg.lib CodeView). The native fork differs in layout. Was
//   ?CreatePooledEvent@CRenderLayerWin32@@QAEJJPAUCNodePool@@PAJ1JPAPAUCPooledEvent@@@Z on a row-local model.
// Callees: CCodaObjectList::GetFree 0x00C3C9A0 / RemoveFree 0x00C3CA30 / Add 0x00C3C9B0 (SDK names; were the row-local CNodePool PAU
//   spellings ?GetFree / ?PopFree / ?PushActive@CNodePool, which this kit retires); CSalVoice::Create is voice slot 1.
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_CSALCONTEXT_ALLOCATE
#include "engine/CSalPlatform.h"
#include "engine/CSalVoice.h"
#include "engine/CodaCaps.h"

int CSalContext::AllocateVoice(const CCodaSource* pSource, CCodaObjectList& voices, int& nPreallocated, int& nVoices, SAL_VOICETYPE type, CSalVoice** ppVoice)
{
    CSalVoice* pVoice = 0;
    int result;
    if (nPreallocated > 0) {
        pVoice = static_cast<CSalVoice*>(voices.GetFree());
        result = pVoice->Create(pSource);
        if (result != 0) {
            pVoice = 0;
        } else {
            voices.RemoveFree();
            voices.Add(pVoice);
            --nPreallocated;
            if (nVoices > 0)
                --nVoices;
        }
    } else {
        switch (type) {
        case HW2DVOICE: pVoice = CreateHw2DVoice(); break;
        case HW3DVOICE: pVoice = CreateHw3DVoice(); break;
        case SW2DVOICE: pVoice = CreateSw2DVoice(); break;
        case SW3DVOICE: pVoice = CreateSw3DVoice(); break;
        }
        if (pVoice == 0) {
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
