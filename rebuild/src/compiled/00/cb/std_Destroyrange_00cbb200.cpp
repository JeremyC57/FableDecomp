// std::_Destroy_range(pair<CCharString, CCountedPointer<..> >* first, .. last, const allocator&) -- run the element destructor on [first, last) of a vector of 12-byte {CCharString, counted pointer} pairs
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pfnDestroy->DeleteFunc, m_pObject->Data are the header CCPPointerInfo's (same offsets).
// Retail: Fable.exe @ 0x00CBB200, 84 bytes, `ret 4`: __fastcall (first ecx, last edx, the empty allocator by const
// reference on the stack, never read). Eight call sites 0x00CBB706 .. 0x00CBD54A (the landed CRecordSet 0x00CBD510
// destructor among them).
// Element (from the body): 12 bytes, a CCharString at +0 and a CCountedPointer {object +4, count block +8}. The
// catalog's `pair<long, CCompositeSurfaceInfo>` is propagated: that pair is 16 bytes and a long at +0 has no destructor.
// Callees: ~CCharString @ 0x0099EAE0, operator delete @ 0x00BFE9BC (the count block).
// Shape: the implicit pair destructor: second (the inlined release on the count-block induction register,
// `lea esi,[edi+8]`) then first (`mov ecx,edi` hoisted above the two zero stores).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00cbb200 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__destroy_aux@PAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@std@@@std@@YIXPAU?$pair@VCCharString@@V?$CCountedPointer@VCEntityScriptBindingBase@@@@@0@0ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#include "fable_string.h"
#include "engine/CCountedPointer.h"
#include "engine/fable_nscript_forward.h"
#include "stlport/fable_containers.h"
class CActiveEntityScriptBase;

typedef std::pair<CCharString, CCountedPointer<CEntityScriptBindingBase> > Entries;
template void __fastcall std::__destroy_aux<Entries*>(Entries*, Entries*, const std::__false_type&);
