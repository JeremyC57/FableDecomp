// NUISystem::CSpellContainer::Initialise() -- the state-component initialisation, then copy every child into the base-spell list and clear the pending spell
// Leaf: ?Initialise@CSpellContainer@NUISystem@@UAEXXZ
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCPPointerInfo members Count->RefCount, Destroy->DeleteFunc, Item->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00545E60, 147 bytes (plain `ret`).
// Callees: NUISystem::NUISystem::CChangingStateComponent::Initialise @ 0x0052C730 (landed), vector<CCountedPointer<CComponent>>::
// _M_insert_overflow(pointer, const T&, const __false_type&, size_type, bool) @ 0x005359D0 (manifest "std::vector::_Reallocate").
// Label: CSpellContainer vtable 0x0124786C slot 43 (rtti-vtables.tsv; slot 43 is Initialise, as the landed CViewport::Initialise
// 0x0054E640); Ego_r.pdb names ?Initialise@CSpellContainer@NUISystem@@UAEXXZ.
// Layout: Children at retail +0xb0, BaseSpells (12-byte STLport vector: start, finish, end of storage) +0x15c, NewSpell
// +0x168 / +0x16c (Ego_r.pdb offsets minus 0x34, as AcceptAssignments 0x00545670).
// Shape: the index loop re-evaluates Children.size() each pass; STLport push_back inlined: room left -> the null-tested
// placement copy (the counted-pointer copy constructor bumps the count) and `_M_finish += 1`; full -> _M_insert_overflow with
// the empty __false_type temporary homed in the top byte of the `push ecx` word, fill 1, at end. ebp holds the zero for the
// placement test and the two NewSpell stores.
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY   // _M_insert_overflow 0x005359D0 is called out of line
#include <new>
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"

#include "engine/NUISystem_CComponent.h"
namespace NUISystem {
class CChangingStateComponent {
public:
    virtual void v000();
    unsigned char _pad04[0xb0 - 4];
    std::vector<CCountedPointer<CComponent> > Children;   // +0xb0
    unsigned char _padbc[0x15c - 0xbc];
public:
    virtual void Initialise();   // 0x0052C730
};
class CSpellContainer : public CChangingStateComponent {
public:
    std::vector<CCountedPointer<CComponent> > BaseSpells;   // +0x15c
    CChangingStateComponent* NewSpellComponent;    // +0x168
    unsigned long            NewSpellIndex;        // +0x16c
    void Initialise();
};

void CSpellContainer::Initialise()
{
    CChangingStateComponent::Initialise();
    for (unsigned long i = 0; i < Children.size(); ++i)
        BaseSpells.push_back(Children[i]);
    NewSpellComponent = 0;
    NewSpellIndex = 0;
}
}
