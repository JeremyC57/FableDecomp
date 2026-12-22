// CCodaEAX::Release() -- delete the EAX listener
// Leaf: ?Release@CCodaEAX@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4E2D0.
// Identity: called by CCodaContext::Release 0x00C3D160 and by the failure path of CCodaContext::CreateEAX 0x00C3DF10 before the object is deleted. The class has ?Release@CCodaEAX@@ in the GameCODA 2.10 SDK (virtual there; no slot of the retail vtable 0x012B87F4 holds this function).
#define FABLE_RETAIL_CCODAEAX_LIFETIME
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

void CCodaEAX::Release()
{
    if (m_pEAXListener) {
        delete m_pEAXListener;
        m_pEAXListener = 0;
    }
}
