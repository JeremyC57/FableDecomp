// CCodaObjectList::RemoveFree() -- take the head object off the free chain
// Leaf: ?RemoveFree@CCodaObjectList@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3CA30, 22 bytes (+ int3 padding), thiscall.
// Name: GameCODA SDK 2.10 CODAApi.lib ObjectList.obj ?RemoveFree@CCodaObjectList@@QAEXXZ, byte-identical to retail (0 non-relocation differences). One source (no PDB name
//   set has GameCODA classes): descriptive line. Was the made-up ?PopFree@CNodePool@@QAEXXZ (CX1_CODALIST_1; the libpk "CNodePool / CPooledNode" names).
// Model: engine/CCodaContext.h (opt-in FABLE_RETAIL_CCODAOBJECTLIST_API; m_pObjects +0x04, m_pFree +0x08, m_nFree +0x0c, m_nObjects +0x10) and engine/CCodaObject.h (FABLE_RETAIL_CCODAOBJECT_LINKS: Insert / Remove / GetNext).
#define FABLE_RETAIL_CCODAOBJECT_LINKS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CCodaObject.h"
#include "engine/CCodaContext.h"

void CCodaObjectList::RemoveFree()
{
    CCodaObject* pObject = m_pFree;
    m_pFree = pObject->GetNext();
    pObject->Remove();
    --m_nFree;
}
