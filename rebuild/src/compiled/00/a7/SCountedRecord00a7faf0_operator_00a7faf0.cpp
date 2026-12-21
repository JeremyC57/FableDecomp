// std::pair<long, CCountedPointer<CNavConnectorNode> >::operator=(const pair&) -- copy first, then the counted pointer's assignment
//   (release the old count block when it differs, share the other's)
// Leaf: ??4?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@std@@QAEAAU01@ABU01@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A7FAF0, length 78 bytes.
// Identity (FableWin.pdb ??4?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@std@@QAEAAU01@ABU01@@Z): its callers, the heap helpers
//   std::__adjust_heap 0x00A81170 and __linear_insert 0x00A834B0 over the CVectorMap<long, CCountedPointer<CNavConnectorNode> > entries,
//   spell this instance and emit the same pick-any copy.
// Shape: the implicit operator= of the shared stlport std::pair (stlport/fable_containers.h) over engine/CCountedPointer.h (its
//   operator= / ReleaseData / ShareData inline). An implicit member has no definition to instantiate, so it is emitted as this row's
//   pick-any COMDAT through an address-of helper (rule-3 home change form (b)); comdat_cmp IDENTICAL to 0x00A81170's and 0x00A834B0's.
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CNavConnectorNode;
typedef std::pair<long, CCountedPointer<CNavConnectorNode> > TNavConnectorEntry;
namespace {   // Fidelity: scaffolding, not retail (emits the implicit operator= as this row's COMDAT; the address-of form of the rule-3 home change)
typedef TNavConnectorEntry& (TNavConnectorEntry::*AssignPtr)(const TNavConnectorEntry&);
template<AssignPtr F> struct CAddressOfAssign { static AssignPtr Get() { return F; } };
template struct CAddressOfAssign<&TNavConnectorEntry::operator=>;
}
