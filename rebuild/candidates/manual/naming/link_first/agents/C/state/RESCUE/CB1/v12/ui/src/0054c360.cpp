// NUISystem::CListArrow::`scalar deleting destructor'(unsigned int flags) -- run the (empty) CListArrow destructor and free the control when bit 0 is set
// Leaf: ??_GCListArrow@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0054C360, 50 bytes, thiscall, `ret 4`.
// Identity (proven): it stores CListArrow's three vtables 0x01248F94 / 0x01248F6C / 0x01248F64 (RTTI .?AVCListArrow@NUISystem@@; the
//   CUIInterface, CObserver and CActionParam sub-objects at +0, +4, +0x18) and calls NUISystem::CSprite::~CSprite 0x0041AB40; it
//   is slot 0 of the primary vtable and the target of the two this-adjusting thunks just before it.
// Callees: NUISystem::CSprite::~CSprite() 0x0041AB40, operator delete 0x00BFE9BC.
// Shape (family M126, representative 0x00546F00): the compiler-generated virtual `??_G` with CListArrow's empty inline destructor
//   (the three vptr stores, then the base destructor).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CLISTARROW_OVERRIDES
#include "fable_compiler.h"
#include "engine/NUISystem_CListArrow.h"
namespace NUISystem {
FABLE_FORCEINLINE CListArrow::~CListArrow()
{
}

// Scaffolding: DestroyOne destroys one object by name, so that this unit writes the class's tables and with them the deleting destructor and its thunks. The destructor is
// inline here and gives no strong copy.
namespace {
void DestroyOne(CListArrow* component)
{
    component->CListArrow::~CListArrow();
}
}
}
