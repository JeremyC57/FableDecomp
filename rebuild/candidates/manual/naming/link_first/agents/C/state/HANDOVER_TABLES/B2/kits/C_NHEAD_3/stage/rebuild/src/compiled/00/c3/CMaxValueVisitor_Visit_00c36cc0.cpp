// CMaxValueVisitor::Visit(CResourceWorld* world) -- raise the running maximum (+4) to the place's value when that is larger
// Leaf: ?Visit@CMaxValueVisitor@@UAEXPAUCResourceWorld@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C36CC0, 40 bytes, thiscall `ret 4`.
// Identity: slot 0 of the visitor vtable 0x012B51E8; the landed constructor 0x00C36DA0 and CVoiceSet::GetMaxValue
//   0x00C37000 model this class and name this slot (`if (item->GetValue() > m_max) m_max = item->GetValue()`).
//   Descriptive (libpk, no PDB/RTTI).
// Callee: the item's value getter 0x00C361E0 (`return +0x164`), declared with its landed spelling ?M@C00c361e0@@QAEMXZ.
// Shape: the getter is called twice (compare, then store); `value > m_max` is `fcomp [esi+4] ; test ah,41h ; jne`.
#define FABLE_RETAIL_CGRIDCURSOR_VISITORS
#include "libpk/CGridCursorOwners.h"

struct C00c361e0 {
    float M();                              // 0x00C361E0
};

void CMaxValueVisitor::Visit(CResourceWorld* world)
{
    C00c361e0* source = reinterpret_cast<C00c361e0*>(world);
    if (source->M() > m_max)
        m_max = source->M();
}
