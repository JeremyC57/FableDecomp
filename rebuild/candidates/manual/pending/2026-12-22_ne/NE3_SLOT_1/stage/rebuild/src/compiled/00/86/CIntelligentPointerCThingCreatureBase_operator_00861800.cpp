// CIntelligentPointer<const CThingTrackNode>::operator=(const CIntelligentPointer&) -- copy assignment: SetPItem(other.GetPItem()); return *this
// Leaf: ??4?$CIntelligentPointer@$$CBVCThingTrackNode@@@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00861800, thiscall, `ret 4`.
// Name: ??4 of this instance is in FableWin.pdb's village_tasks.obj, the object of the retail neighbours.
//   Placement (best guess, rebuild/oracles/placement_guesses.tsv): the operator= bodies of all instances are byte-identical and nothing
//   references this copy; retail run Get 0x008617F0, op= 0x00861800, -> 0x00861820, != 0x00861830 repeats the FableWin order; CVillageTaskPatrol::PatrolStart has this type.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CBaseIntelligentPointer::SetPItem 0x00A01B90.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#include "engine/CIntelligentPointer.h"

class CThingTrackNode;

template <class T> CIntelligentPointer<T>& CIntelligentPointer<T>::operator=(const CIntelligentPointer& other)
{
    SetPItem(other.GetPItem());
    return *this;
}

template CIntelligentPointer<const CThingTrackNode>& CIntelligentPointer<const CThingTrackNode>::operator=(const CIntelligentPointer<const CThingTrackNode>& other);
