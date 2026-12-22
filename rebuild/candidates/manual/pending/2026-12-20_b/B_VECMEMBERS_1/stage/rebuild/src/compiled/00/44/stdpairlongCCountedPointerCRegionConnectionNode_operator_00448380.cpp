// std::pair<EGameAction, CCountedPointer<const CInputTypeBase> >::operator=(const pair&) -- copy first, then the counted pointer's assignment
// Leaf: ??4?$pair@W4EGameAction@@V?$CCountedPointer@$$CBVCInputTypeBase@@@@@std@@QAEAAU01@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00448380, 78 bytes, thiscall `ret 4`, returns this; speed mode.
// Identity: called by std::__linear_insert 0x00448E90 and the heap helper 0x00448950 over the same entries; the first names it.
// Shape: the implicit operator= of the shared std::pair over engine/CCountedPointer.h, emitted as in the landed 0x00A7FAF0.
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA    // the copy of ReleaseData as its home 0x00447760
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
#include "engine/EGameAction.h"
class CInputTypeBase;
typedef std::pair<EGameAction, CCountedPointer<const CInputTypeBase> > TInputEntry;
namespace {   // Fidelity: scaffolding, not retail (emits the implicit operator= as this row's COMDAT; the form of 0x00A7FAF0)
typedef TInputEntry& (TInputEntry::*AssignPtr)(const TInputEntry&);
template<AssignPtr F> struct CAddressOfAssign { static AssignPtr Get() { return F; } };
template struct CAddressOfAssign<&TInputEntry::operator=>;
}
