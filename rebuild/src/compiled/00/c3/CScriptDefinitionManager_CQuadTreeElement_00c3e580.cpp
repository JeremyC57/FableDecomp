// CSalPlatform::Release() -- the native fork of the SDK body: CSalContext::Release (0x00C4D1F0), then the output configuration, the mixer,
//   the output and reverb output streams deleted, the software 2D / 3D voice arrays deleted with delete[], and the hardware layer
//   released (CSalHw slot 2) and forgotten
// Leaf: ?Release@CSalPlatform@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E580, 191 bytes, plain `ret`; slot 3 of the CSalPlatform vftable 0x012B5BC0, also called
//   directly by ~CSalPlatform 0x00C3F380.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalPlatform.obj ?Release@CSalPlatform@@UAEXXZ
//   (strong / nodup, 201 bytes, public virtual: U). The native fork differs in control flow (67 instruction differences): the SDK guards
//   the mixer / streams / voice arrays with one `if (m_pMixer)` and nulls fewer pointers; retail tests each pointer, nulls m_pMixer,
//   m_pOutputStream and both voice arrays, and keeps the SDK's per-object deletes (virtual deleting destructor slot 0, flag 1; delete[]
//   through the vector deleting destructor, flag 3, with ::operator delete 0x00BFE9BC for an empty array). Was
//   ?Shutdown@CScriptDefinitionManager@@QAEXXZ on a row-local model with cast interfaces.
// Members: engine/CSalPlatform.h (SDK CodeView): m_pOutputConfig +0x188 (engine/CSalOutputConfig.h), m_pMixer +0x58 (CSalMixer.h),
//   m_pOutputStream +0x180 / m_pReverbOutputStream +0x184 (CSalOutput, CSalOutputKS.h), m_Sw2DVoiceMem +0x174 / m_Sw3DVoiceMem +0x178,
//   m_pHw +0x1D4 (CSalHw, CSalOpenAL.h FABLE_RETAIL_CSALHW_VIRTUALS: Release is slot 2).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_STATIC_CTOR_PASS30
#define FABLE_RETAIL_CSALSWBASEVOICE_CTOR
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW2D_INITPLAY
#define FABLE_RETAIL_CSALSW2D_CREATE
#define FABLE_RETAIL_CSALSW2D_INITPARAMS
#define FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSW3D_CREATE
#define FABLE_RETAIL_CSALSW3D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CodaPlatformDesc.h"
#include "engine/CSalSw2DVoice.h"
#include "engine/CSalSw3DVoice.h"
#include "engine/CSalPlatform.h"
#include "engine/CSalMixer.h"
#include "engine/CSalOutputKS.h"
#include "engine/CSalOutputConfig.h"
#include "engine/CSalOpenAL.h"

void CSalPlatform::Release()
{
    CSalContext::Release();
    delete m_pOutputConfig;
    if (m_pMixer) {
        delete m_pMixer;
        m_pMixer = 0;
    }
    if (m_pOutputStream) {
        delete m_pOutputStream;
        m_pOutputStream = 0;
    }
    delete m_pReverbOutputStream;
    if (m_Sw2DVoiceMem) {
        delete [] m_Sw2DVoiceMem;
        m_Sw2DVoiceMem = 0;
    }
    if (m_Sw3DVoiceMem) {
        delete [] m_Sw3DVoiceMem;
        m_Sw3DVoiceMem = 0;
    }
    if (m_pHw) {
        m_pHw->Release();
        m_pHw = 0;
    }
}
