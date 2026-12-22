// CIntelligentPointer<CThingMarker>::operator=(const CIntelligentPointer&) -- copy assignment: SetPItem(other.GetPItem()); return *this
// Leaf: ??4?$CIntelligentPointer@VCThingMarker@@@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B2550, thiscall, `ret 4`.
// Name: descriptive. The retail predecessor 0x006B2500 is CIntelligentPointer<CThingMarker>'s constructor from CThingMarker*, and
//   CAtmosProcess::PRainPlayer (Ego_r.pdb) has this type; no PDB set lists the operator= instance itself.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CBaseIntelligentPointer::SetPItem 0x00A01B90.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#include "engine/CIntelligentPointer.h"

class CThingMarker;

template <class T> CIntelligentPointer<T>& CIntelligentPointer<T>::operator=(const CIntelligentPointer& other)
{
    SetPItem(other.GetPItem());
    return *this;
}

template CIntelligentPointer<CThingMarker>& CIntelligentPointer<CThingMarker>::operator=(const CIntelligentPointer<CThingMarker>& other);
