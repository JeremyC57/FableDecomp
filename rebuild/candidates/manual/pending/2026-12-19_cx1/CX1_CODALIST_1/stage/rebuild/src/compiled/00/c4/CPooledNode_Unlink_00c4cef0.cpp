// CCodaObject::Remove() -- unlink the object from its neighbours and clear both links
// Leaf: ?Remove@CCodaObject@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4CEF0, 37 bytes (+ int3 padding), thiscall.
// Name: GameCODA SDK 2.10 CODAApi.lib Object.obj ?Remove@CCodaObject@@QAEXXZ, byte-identical to retail (0 non-relocation differences). One source (no PDB name
//   set has GameCODA classes): descriptive line. Was the made-up ?Unlink@CPooledNode@@QAEXXZ (CX1_CODALIST_1; the libpk "CNodePool / CPooledNode" names).
// Model: engine/CCodaObject.h (opt-in FABLE_RETAIL_CCODAOBJECT_LINKS).
#define FABLE_RETAIL_CCODAOBJECT_LINKS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CCodaObject.h"
#include "engine/CCodaContext.h"

void CCodaObject::Remove()
{
    if (m_pPrev)
        m_pPrev->m_pNext = m_pNext;
    if (m_pNext)
        m_pNext->m_pPrev = m_pPrev;
    m_pPrev = 0;
    m_pNext = 0;
}
