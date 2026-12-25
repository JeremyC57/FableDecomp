// std::vector<pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > >::push_back(const T& x) -- STLport push_back with the overflow path out of line
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00CBD310, length 96 bytes.
// Leaf: ?push_back@?$vector@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@V?$allocator@U?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@@2@@std@@QAEXABU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@2@@Z
// Callees: CCharString::CCharString(const CCharString&) @ 0x0099EC30, _M_insert_overflow @ 0x00CBC940
//          (manifest label "CScriptThing_VectorReallocate").
// The manifest's "C3DAnimFile::AddSkeletonMorph" label is propagated noise. Vector layout {start +0,
// finish +4, end_of_storage +8}; element = the pair {CCharString first +0, CCountedPointer second +4}
// (PDB: 12 bytes, PImp at +4). With room left, placement-new copies the element at finish (VC's null
// test on the placement pointer, the string copy out of line, the counted pointer inline with its count
// bump) and finish is re-read and advanced by 12. Otherwise the STLport overflow helper gets
// (finish, &thing, a __false_type tag temporary homed in the dead argument slot, 1, true).

#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/CCountedPointer.h"
class CEntityScriptBindingBase;
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#include "stlport/fable_containers.h"
template void std::vector<std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > >::push_back(const std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> >&);
