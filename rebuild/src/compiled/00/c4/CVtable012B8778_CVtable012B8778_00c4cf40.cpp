// CCodaObject::~CCodaObject() -- the GameCODA object destructor: unhook the object from its list neighbours, clear its links, then the
//   inline CCodaObjectBase destructor restores the root vftable 0x012B5868
// Leaf: ??1CCodaObject@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4CF40, length 49 bytes (+ int3 padding): own vftable 0x012B8778 (one slot: the scalar
//   deleting destructor 0x00C4CF80), the inline unlink (one zero register for the tests and the clears), the root vftable 0x012B5868.
// Name (wfn4 F-N2-4; was ??1CVtable_012B8778@@UAE@XZ on a row-local model named by its vftable): GameCODA SDK 2.10 ??1CCodaObject@@UAE@XZ
//   (CODAApi.lib Object.obj, no PDB; one-source, DESCRIPTIVE line): engine/CCodaObject.h is the SDK class (vptr, m_pPrev +4, m_pNext +8,
//   12 bytes), and the landed ~CCodaListener 0x00C3D7B0 already tail-jumps here under this spelling. The 0x012B8778 vftable has one
//   slot, so the header's release profile without the nine Is* virtuals is the retail one (FABLE_RETAIL_PASS22_CCODA3D_CREATE); the
//   root destructor is the inline one of engine/CCodaObjectBase.h (FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR, NF404).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CCodaObject.h"
// TU: the SDK object (Object.obj) keeps this destructor out of line in its own scalar deleting destructor 0x00C4CF80 (`call 0x00C4CF40`);
//   VC7.1 /O2 here would expand it there (71 bytes v 30), so automatic inlining is off for this definition (the /Ob1 behaviour: only
//   functions marked inline expand; the inline ~CCodaObjectBase still does).
#pragma auto_inline(off)

CCodaObject::~CCodaObject()
{
    if (m_pPrev)
        m_pPrev->m_pNext = m_pNext;
    if (m_pNext)
        m_pNext->m_pPrev = m_pPrev;
    m_pPrev = 0;
    m_pNext = 0;
}
#pragma auto_inline(on)
