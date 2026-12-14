// std::vector::erase(iterator position) [vector<CCountedPointer<T> >] -- erase one counted pointer: shift the tail down one slot, release and clear the vacated last slot, return the position
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountBlock (= CCPPointerInfo) members References->RefCount, Destroy->DeleteFunc, Object->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0084F570, length 97 bytes (+15 int3 padding).
// NOT CScriptBase::RemovePredicate (propagated label): an STLport vector<CCountedPointer<T> >::erase(iterator) on
// 8-byte elements (callers 0x0084E37B, 0x0084E85F). Callees: the STLport `__copy` for random-access ranges @ 0x0084F330
// (`__fastcall` first/last in ecx/edx; result, `const random_access_iterator_tag&`, `(int*)0` on the stack;
// manifest calls it _Move), operator delete @ 0x00BFE9BC. The counted pointer's count block is {count, __fastcall
// destroy(object), object}. Element type unknown (descriptive name).
// Shape: STLport `if (pos + 1 != end()) __copy_ptrs(pos + 1, _M_finish, pos, ...); --_M_finish; _Destroy(_M_finish);`
// with the counted pointer's inline destructor (null test, `dec [count]`, re-read, destroy + delete, then both words
// zeroed); the empty iterator tag sits in the dead `position` argument slot in retail.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0084f570 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?erase@?$vector@V?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@V?$allocator@V?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@@std@@@std@@QAEPAV?$CCountedPointer@VCSubComponentBase@NCameraModes@@@@PAV3@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_ERASE_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"

namespace NCameraModes { class CSubComponentBase; }
namespace std {
typedef CCountedPointer<NCameraModes::CSubComponentBase> CameraComponent;
template vector<CameraComponent>::iterator vector<CameraComponent>::erase(iterator);
}
