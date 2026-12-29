// std::vector::erase(iterator position) -- (vector<pair<const CRegion*, C3DVector> >) STLport single-element erase: when position is not the last element, assign the tail [position + 1, finish) down onto it through the out-of-line __copy; drop finish by one element (trivial destructor); return position
// Leaf: ?erase@?$vector@U?$pair@PBVCRegion@@VC3DVector@@@std@@V?$allocator@U?$pair@PBVCRegion@@VC3DVector@@@std@@@2@@std@@QAEPAU?$pair@PBVCRegion@@VC3DVector@@@2@PAU32@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0057FD32, 42 bytes (+ int3 padding to 44), thiscall, `ret 4`, returns position.
// Identity (proven): vector<pair<const CRegion*, C3DVector> >::erase(iterator); evidence: its only caller is the landed CTCHeroStats::RemoveHousePosition 0x0057ADF7 (Ego_r.pdb CTCHeroStats::HousePositions is vector<pair<const CRegion*, C3DVector> >); 16-byte stride; its __copy 0x0057F188 is the landed __copy<pair<const CRegion*, C3DVector>*>.
// Label: the manifest's "GetNewTreeNode" is propagated across byte-identical bodies (family H014: seven rows that differ only in
//   the element stride (here 16 bytes: `lea ecx,[edi+10h]`, `add [esi+4],-10h`) and the __copy call; retail has
//   no identical-code folding, so each address is one instantiation); this is STLport 4.6 `vector::erase(iterator)`.
// Callees: std::__copy<pair<const CRegion*, C3DVector>*, pair<const CRegion*, C3DVector>*, int> @ 0x0057F188 (`__fastcall`: position + 1 in ecx, finish in edx; position, the
//   `random_access_iterator_tag` reference -- homed in the dead high byte of the position argument slot -- and
//   `(int*)0` on the stack).
// Body: STLport 4.6 `if (__position + 1 != end()) __copy_ptrs(__position + 1, _M_finish, __position, _TrivialAss());
//   --_M_finish; _Destroy(_M_finish); return __position;` with __copy_ptrs(__false_type) = `__copy(first, last, result,
//   random_access_iterator_tag(), (ptrdiff_t*)0)`; stlport/fable_containers.h, instantiated here; VC7.1 leaves
//   __copy out of line by itself.
// Pragma: optimize("s", on) -- a frame-pointer size TU (`push ebp ; mov ebp,esp`).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR
#include "fable_compiler.h"
#include "stlport/fable_containers.h"
#pragma pack(push, 1)
#include "engine/C3DVector.h"
#pragma pack(pop)
class CRegion;
typedef std::pair<const CRegion*, C3DVector> TElem;
template std::vector<TElem>::iterator std::vector<TElem>::erase(std::vector<TElem>::iterator);
