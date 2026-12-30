// public: std::pair<long, CCountedPointer<CNavConnectorNode>> * __thiscall CVectorMap<long, CCountedPointer<CNavConnectorNode>, CKeyPairCompareLess<long, CCountedPointer<CNavConnectorNode>>>::UpperBound(long const &)
// Leaf: ?UpperBound@?$CVectorMap@JV?$CCountedPointer@VCNavConnectorNode@@@@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@@QAEPAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@std@@ABJ@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A7DDA0, oracle length 82 bytes.
// Name: the STLport 4.6 form of this body on its real element types (no PDB name set lists this instance).
#define FABLE_RETAIL_CVECTORMAP_PODIUM_UPPERBOUND
#define FABLE_RETAIL_CCOUNTEDPOINTER
#include "engine/CCountedPointer.h"
#include "engine/CVectorMap.h"
class CNavConnectorNode;
typedef CCountedPointer<CNavConnectorNode> CNavConnectorNodePtr;
template std::pair<long, CNavConnectorNodePtr>* CVectorMap<long, CNavConnectorNodePtr, CKeyPairCompareLess<long, CNavConnectorNodePtr> >::UpperBound(const long&);
