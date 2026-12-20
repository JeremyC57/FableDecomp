// CCodaObject::Insert(CCodaObject* pPrev, CCodaObject* pNext) -- link the object between two neighbours (either may be null)
// Leaf: ?Insert@CCodaObject@@QAEXPAV1@0@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C4CED0, 31 bytes (+ int3 padding), thiscall.
// Name: GameCODA SDK 2.10 CODAApi.lib Object.obj ?Insert@CCodaObject@@QAEXPAV1@0@Z, byte-identical to retail (0 non-relocation differences). One source (no PDB name
//   set has GameCODA classes): descriptive line. Was the made-up ?Link@CPooledNode@@QAEXPAU1@0@Z (CX1_CODALIST_1; the libpk "CNodePool / CPooledNode" names).
// Model: engine/CCodaObject.h (opt-in FABLE_RETAIL_CCODAOBJECT_LINKS).
#define FABLE_RETAIL_CCODAOBJECT_LINKS
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#include "engine/CCodaObject.h"
#include "engine/CCodaContext.h"

void CCodaObject::Insert(CCodaObject* pPrev, CCodaObject* pNext)
{
    if (pPrev)
        pPrev->m_pNext = this;
    if (pNext)
        pNext->m_pPrev = this;
    m_pPrev = pPrev;
    m_pNext = pNext;
}
