// CBaseRenderer::GetPin(int n) -- strmbase renbase.cpp: under m_ObjectCreationLock, 0 for any pin but the first; the renderer's input pin, created on the first call
// Vendor-proof: strmbase-dxsdk-sum2004(BaseClasses/renbase.cpp) ?GetPin@CBaseRenderer@@UAEPAVCBasePin@@H@Z -- 207 bytes verified against Fable.exe 0x00CA6A30
// Leaf: ?GetPin@CBaseRenderer@@UAEPAVCBasePin@@H@Z
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CA6A30, oracle length 207 bytes. Built under /EHsc.
// Place: slot 7 of the CUnknown tables 0x012BF498, 0x012BF5D8 and 0x0129D08C. Callee: ??0CRendererInputPin@@QAE@PAVCBaseRenderer@@PAJPBG@Z 0x00CA4F40.
// Layout: engine/CRendererInputPin.h.
#include "engine/CRendererInputPin.h"

CBasePin* CBaseRenderer::GetPin(int n)
{
    CAutoLock cObjectCreationLock(&m_ObjectCreationLock);
    if (n != 0)
        return 0;
    if (m_pInputPin == 0) {
        long hr = 0;
        m_pInputPin = new CRendererInputPin(this, &hr, L"In");
        if (m_pInputPin == 0)
            return 0;
        if (hr < 0) {
            delete m_pInputPin;
            m_pInputPin = 0;
            return 0;
        }
    }
    return m_pInputPin;
}
