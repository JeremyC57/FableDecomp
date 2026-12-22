// CIntelligentPointer<CThingDeadCreature>::operator=(const CIntelligentPointer&) -- copy assignment: SetPItem(other.GetPItem()); return *this
// Leaf: ??4?$CIntelligentPointer@VCThingDeadCreature@@@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00936770, thiscall, `ret 4`.
// Name: ??4 of this instance is in FableWin.pdb's ai_state_group_minion_react_to_corpse.obj, the object of the retail neighbours.
//   Placement (best guess, rebuild/oracles/placement_guesses.tsv): the operator= bodies of all instances are byte-identical and nothing
//   references this copy; retail predecessor is a member of the same T.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CBaseIntelligentPointer::SetPItem 0x00A01B90.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#include "engine/CIntelligentPointer.h"

class CThingDeadCreature;

template <class T> CIntelligentPointer<T>& CIntelligentPointer<T>::operator=(const CIntelligentPointer& other)
{
    SetPItem(other.GetPItem());
    return *this;
}

template CIntelligentPointer<CThingDeadCreature>& CIntelligentPointer<CThingDeadCreature>::operator=(const CIntelligentPointer<CThingDeadCreature>& other);
