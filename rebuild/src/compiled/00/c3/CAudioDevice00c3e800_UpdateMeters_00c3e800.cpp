// CSalPlatform::ProcessXtc() -- run the cross-talk canceller over this frame of the software mixer: with an output, a software 3D voice playing and no headphones the states of the front and the rear pair (+0x5c, +0xe8) are cleared on the first use and then process the mixer's front buffers and, from four channels on, its rear buffers; otherwise the next use clears them again
// Leaf: ?ProcessXtc@CSalPlatform@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3E800, 142 bytes (+ int3 padding), __fastcall, plain `ret`.
// Name: SDK 2.10 (CODAApi.lib, SalPlatform.obj); the members are the SDK's (CODAApiDbg.lib, class CSalPlatform). Single caller CCodaContext::Process
//   0x00C3D470 (at 0x00C3D582).
// Callee: CSalXTC::Process(int*, int*) 0x00C547D0.
// Shape: the constant 1 of the mode compare (`mov eax,1 ; cmp ecx,eax`) is reused for the latch store; two inline
//   memsets (`mov ecx,23h ; lea edi ; rep stosd` each) share the zero eax; the "else" clears the latch and falls into the
//   shared exit.
#include <string.h>
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#define FABLE_RETAIL_CSALXTC_PROCESS
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALMIXER_CHANNEL_FRAME
#include "engine/CSalPlatform.h"
#include "engine/CSalMixer.h"

void CSalPlatform::ProcessXtc()
{
    if (!m_pOutputStream)
        return;
    if (m_nSw3DVoicesPlaying && m_SWOutputConfig != C_OUTPUT_HEADPHONES) {
        if (!m_bXtcProcessing) {
            m_bXtcProcessing = true;
            memset(&m_xtcFront, 0, sizeof(m_xtcFront));
            memset(&m_xtcRear, 0, sizeof(m_xtcRear));
        }
        m_xtcFront.Process(m_pMixer->GetMixBufs()[0], m_pMixer->GetMixBufs()[1]);
        if (m_nSWOutputChannels >= 4)
            m_xtcRear.Process(m_pMixer->GetMixBufs()[2], m_pMixer->GetMixBufs()[3]);
    } else
        m_bXtcProcessing = false;
}
