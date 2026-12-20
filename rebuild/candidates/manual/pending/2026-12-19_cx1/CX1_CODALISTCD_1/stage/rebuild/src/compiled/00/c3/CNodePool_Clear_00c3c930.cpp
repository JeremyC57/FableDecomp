// CCodaObjectList::Release() -- empty the list: a static (preallocated) list forgets both chains and switches recycling off (free count -1); a heap list deletes every object on its active chain
// Leaf: ?Release@CCodaObjectList@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C930, 79 bytes (+ int3 padding), thiscall.
// Name: GameCODA SDK 2.10 CODAApi.lib ObjectList.obj ?Release@CCodaObjectList@@QAEXXZ, byte-identical to retail (0 non-relocation differences). One source (no PDB name
//   set has GameCODA classes): descriptive line. Was the made-up ?Clear@CNodePool@@QAEXXZ (CX1_CODALIST_1; the libpk "CNodePool / CPooledNode" names).
// Model: engine/CCodaContext.h (opt-in FABLE_RETAIL_CCODAOBJECTLIST_API; m_pObjects +0x04, m_pFree +0x08, m_nFree +0x0c, m_nObjects +0x10) and engine/CCodaObject.h (FABLE_RETAIL_CCODAOBJECT_LINKS: Insert / Remove / GetNext).
#define FABLE_RETAIL_CCODAOBJECT_LINKS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CCodaObject.h"
#include "engine/CCodaContext.h"

void CCodaObjectList::Release()
{
    if (m_nFree >= 0) {
        m_pObjects = 0;
        m_pFree = 0;
        m_nObjects = 0;
        m_nFree = -1;
        return;
    }
    while (m_pObjects) {
        CCodaObject* pObject = m_pObjects;
        m_pObjects = m_pObjects->GetNext();
        delete pObject;
        --m_nObjects;
    }
}
