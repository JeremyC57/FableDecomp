// CSalPlatform::CreateReverb(CSalReverb** ppReverb) -- takes the reverb of the hardware device, or makes the software reverb when there is no device, and creates it
// Leaf: ?CreateReverb@CSalPlatform@@QAEHPAPAVCSalReverb@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3E640, length 229 bytes, thiscall, `ret 4`. Built under /EHsc.
// Callees: CodaMalloc 0x00C3C360 (the class operator new), CSalSwReverb::CSalSwReverb 0x00C54090; the unwind funclet 0x01215100 frees through 0x00C33100.
// Name: GameCODA 2.10 SDK CODAApi.lib SalPlatform.obj defines the symbol; its body allocates with CodaMalloc and calls ??0CSalSwReverb@@QAE@XZ, as here. The caller is
//   CCodaEnvironment::Create 0x00C40750. Was the propagated CAIStateGroupBase::InitializeRenderer.
// Shape: the reverb pointer is read again from the member (+0x17C) after each virtual call; without a reverb the result is -5; when Create fails the reverb is released
//   and deleted and Create's error is returned.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALPLATFORM_REVERB_EAX
#define FABLE_RETAIL_CSALPLATFORM_CREATE_REVERB
#define FABLE_RETAIL_CSALOPENAL_CREATE_VOICE
#define FABLE_RETAIL_CSALOPENAL_VIRTUAL_SLOTS
#define FABLE_RETAIL_CSALHW_VIRTUALS
#define FABLE_RETAIL_CSALHW_CREATE_REVERB
#include "engine/CSalPlatform.h"
#include "engine/CSalOpenAL.h"
#include "engine/CSalSwReverb.h"

int CSalPlatform::CreateReverb(CSalReverb** ppReverb)
{
    if (m_pHw)
        m_pReverb = m_pHw->CreateReverb();
    else
        m_pReverb = new CSalSwReverb;
    if (!m_pReverb)
        return -5;
    int error = m_pReverb->Create(this);
    if (error) {
        m_pReverb->Release();
        delete m_pReverb;
        m_pReverb = 0;
        return error;
    }
    *ppReverb = m_pReverb;
    return 0;
}
