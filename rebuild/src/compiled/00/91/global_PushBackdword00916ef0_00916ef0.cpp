// std::vector<const CCharString*>::push_back(const CCharString* const&) -- store the pointer at the end when there is room, else grow by one
// Leaf: ?push_back@?$vector@PBVCCharString@@V?$allocator@PBVCCharString@@@std@@@std@@QAEXABQBVCCharString@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00916EF0, 50 bytes.
// Callee: _M_insert_overflow 0x00916D50 (one element, at the end; its empty __true_type tag is homed in the dead argument slot).
// Element type: its caller CAIStateGroup_ThrowLogsOnFire::Update 0x00917130 fills the animation name list of the group with it.
class CCharString;
#include "stlport/fable_containers.h"
template void std::vector<const CCharString*>::push_back(const CCharString* const&);
