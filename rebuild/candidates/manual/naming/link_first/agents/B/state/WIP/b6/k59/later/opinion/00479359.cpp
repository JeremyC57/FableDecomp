// std::list<COpinionTransientOffset>::size() const -- STLport 4.6: count the nodes
// Leaf: ?size@?$list@VCOpinionTransientOffset@@V?$allocator@VCOpinionTransientOffset@@@std@@@std@@QBEIXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00479359, 16 bytes, compiled for size.
// Identity: called by TransferBinaryOut 0x0047931E only, for the count it writes. Was List::CalcStringLength (propagated label).
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "engine/COpinionTransientOffset.h"
#pragma optimize("s", on)
template unsigned int std::list<COpinionTransientOffset>::size() const;
