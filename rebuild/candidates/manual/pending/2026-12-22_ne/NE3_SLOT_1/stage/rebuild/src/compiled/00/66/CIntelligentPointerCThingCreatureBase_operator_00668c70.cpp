// CIntelligentPointer<const CThingCreatureBase>::operator=(const CIntelligentPointer&) -- copy assignment: SetPItem(other.GetPItem()); return *this
// Leaf: ??4?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00668C70, thiscall, `ret 4`.
// Name: ??4 of this instance is in FableWin.pdb's thing_creature_base.obj, the object of the retail neighbours.
//   Placement (best guess, rebuild/oracles/placement_guesses.tsv): the operator= bodies of all instances are byte-identical and nothing
//   references this copy; retail predecessor is a member of the same T.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CBaseIntelligentPointer::SetPItem 0x00A01B90.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#include "engine/CIntelligentPointer.h"

class CThingCreatureBase;

template <class T> CIntelligentPointer<T>& CIntelligentPointer<T>::operator=(const CIntelligentPointer& other)
{
    SetPItem(other.GetPItem());
    return *this;
}

template CIntelligentPointer<const CThingCreatureBase>& CIntelligentPointer<const CThingCreatureBase>::operator=(const CIntelligentPointer<const CThingCreatureBase>& other);
