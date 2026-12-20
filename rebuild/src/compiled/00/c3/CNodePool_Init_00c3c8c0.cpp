// CCodaObjectList::CreateStatic(CCodaObject* pObjects, unsigned int nSize, unsigned int nObjects) -- thread a preallocated block of nObjects objects, nSize bytes apart, onto the free chain
// Leaf: ?CreateStatic@CCodaObjectList@@QAEXPAVCCodaObject@@II@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3C8C0, 103 bytes (+ int3 padding), thiscall.
// Name: GameCODA SDK 2.10 CODAApi.lib ObjectList.obj ?CreateStatic@CCodaObjectList@@QAEXPAVCCodaObject@@II@Z, byte-identical to retail (0 non-relocation differences). One source (no PDB name
//   set has GameCODA classes): descriptive line. Was the made-up ?Init@CNodePool@@QAEXPAXJJ@Z (CX1_CODALIST_1; the libpk "CNodePool / CPooledNode" names).
// Model: engine/CCodaContext.h (opt-in FABLE_RETAIL_CCODAOBJECTLIST_API; m_pObjects +0x04, m_pFree +0x08, m_nFree +0x0c, m_nObjects +0x10) and engine/CCodaObject.h (FABLE_RETAIL_CCODAOBJECT_LINKS: Insert / Remove / GetNext).
#define FABLE_RETAIL_CCODAOBJECT_LINKS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CCodaObject.h"
#include "engine/CCodaContext.h"

void CCodaObjectList::CreateStatic(CCodaObject* pObjects, unsigned int nSize, unsigned int nObjects)
{
    CCodaObject* pPrev = 0;
    CCodaObject* pObject = pObjects;
    CCodaObject* pNext = (CCodaObject*)((char*)pObjects + nSize);
    long n = nObjects;
    while (--n) {
        pObject->Insert(pPrev, pNext);
        pPrev = pObject;
        pObject = pNext;
        pNext = (CCodaObject*)((char*)pNext + nSize);
    }
    m_pFree = pObjects;
    m_nFree = nObjects;
}
