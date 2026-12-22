// CCodaEAX::~CCodaEAX() -- delete the EAX listener, then the root object goes
// Leaf: ??1CCodaEAX@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4F220, oracle length 91 bytes. Built under /EHsc.
// Identity: stores the vtable 0x012B87F4, as the constructor 0x00C4E2A0 does; called by the deleting destructor 0x00C4F200, slot 0 of that table. The class is in the GameCODA 2.10 SDK (CodaEAX.obj expands the destructor in ??_GCCodaEAX).
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAEAX_LIFETIME
#include "engine/CCodaEAX.h"
#include "engine/CEAXListener.h"

CCodaEAX::~CCodaEAX()
{
    if (m_pEAXListener) {                               // the body of CCodaEAX::Release 0x00C4E2D0, expanded here in retail
        delete m_pEAXListener;
        m_pEAXListener = 0;
    }
}
