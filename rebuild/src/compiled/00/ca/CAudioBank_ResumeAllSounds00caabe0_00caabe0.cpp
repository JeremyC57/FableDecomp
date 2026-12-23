// Leaf: ?Pause@CBaseFilter@@UAGJXZ
// Flags: /EHsc
#define FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
#include "engine/CBasePin.h"

long __stdcall CBaseFilter::Pause()
{
    CAutoLock cObjectLock(m_pLock);
    if (m_State == State_Stopped) {
        int cPins = GetPinCount();
        for (int c = 0; c < cPins; c++) {
            CBasePin* pPin = GetPin(c);
            if (pPin->IsConnected()) {
                long hr = pPin->Active();
                if (hr < 0)
                    return hr;
            }
        }
    }
    m_State = State_Paused;
    return S_OK;
}
