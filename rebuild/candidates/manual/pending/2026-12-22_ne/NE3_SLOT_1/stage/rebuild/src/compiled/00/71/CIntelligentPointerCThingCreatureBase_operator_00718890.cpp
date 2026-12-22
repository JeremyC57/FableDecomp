// CIntelligentPointer<CScriptGameResourceObjectScriptedThing>::operator=(const CIntelligentPointer&) -- copy assignment: SetPItem(other.GetPItem()); return *this
// Leaf: ??4?$CIntelligentPointer@VCScriptGameResourceObjectScriptedThing@@@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00718890, thiscall, `ret 4`.
// Name: ??4 of this instance is in FableWin.pdb's tc_scripted_control.obj, the object of the retail neighbours.
//   Placement (best guess, rebuild/oracles/placement_guesses.tsv): the operator= bodies of all instances are byte-identical and nothing
//   references this copy; retail predecessor is a member of the same T.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CBaseIntelligentPointer::SetPItem 0x00A01B90.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#include "engine/CIntelligentPointer.h"

class CScriptGameResourceObjectScriptedThing;

template <class T> CIntelligentPointer<T>& CIntelligentPointer<T>::operator=(const CIntelligentPointer& other)
{
    SetPItem(other.GetPItem());
    return *this;
}

template CIntelligentPointer<CScriptGameResourceObjectScriptedThing>& CIntelligentPointer<CScriptGameResourceObjectScriptedThing>::operator=(const CIntelligentPointer<CScriptGameResourceObjectScriptedThing>& other);
