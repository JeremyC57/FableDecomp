// Leaf: ?Stop@CBaseFilter@@UAGJXZ
// Flags: /EHsc
#define FABLE_RETAIL_STRMBASE_TABLES
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_PASS23
#define FABLE_RETAIL_CDYNAMICOUTPUTPIN_CTORS
#include "engine/CBasePin.h"

long __stdcall CBaseFilter::Stop()
{
    CAutoLock cObjectLock(m_pLock);
    long hr = S_OK;
    if (m_State != State_Stopped) {
        int cPins = GetPinCount();
        for (int c = 0; c < cPins; c++) {
            CBasePin* pPin = GetPin(c);
            if (pPin->IsConnected()) {
                long hrTmp = pPin->Inactive();
                if (hrTmp < 0 && hr >= 0)
                    hr = hrTmp;
            }
        }
    }
    m_State = State_Stopped;
    return hr;
}
