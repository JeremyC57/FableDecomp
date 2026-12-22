// CGenericList<CBasePin>::~CGenericList() -- compiler-generated: jump to ~CBaseList
// Leaf: ??1?$CGenericList@VCBasePin@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CA7A10.
// Name: DirectShow base classes, amfilter.h: CEnumPins (class table 0x012BF69C) has `CGenericList<CBasePin> m_PinCache` at +0x18; the class template adds nothing to CBaseList, as in the landed
//   CGenericList<CMsg> 0x00CB0CA0.

class CBasePin;

#include "engine/CBaseList.h"

namespace {   // Fidelity: scaffolding, not retail (the smallest use of the implicit destructor, so that this object emits it; never called)
void Destroy(CGenericList<CBasePin>* object) { object->CGenericList<CBasePin>::~CGenericList(); }
}
