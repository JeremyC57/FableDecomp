// C3DMeshObject::GetNoDummyObjects(const CCharString& name) const -- how many dummy objects the mesh statistics hold under the name's CRC (FindDummyObjectsEnd - FindDummyObjectsBegin over 56-byte pairs)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A36480, 90 bytes (+ int3 padding), `ret 4`.
// Identity: Ego_r.pdb `?GetNoDummyObjects@C3DMeshObject@@QBEJABVCCharString@@@Z`; callers 0x004BE09A / 0x004C0AD5. The catalog's
//   "CTCInventoryAbilities_Helper_GetCount" is propagated/descriptive (the callees carry the propagated
//   "CTCInventoryAbilities::AddLearnedExpression" label; they are the C3DMeshStats range finders).
// Callees: CRC Calc @ 0x004014A0, C3DMeshStats::FindDummyObjectsEnd(unsigned long) const @ 0x00A2E970 (UpperBound 0x00A317E0
//   inside), C3DMeshStats::FindDummyObjectsBegin(unsigned long) const @ 0x00A2E960 (LowerBound 0x00A31790 inside).
// Element: std::pair<unsigned long, C3DDummyObject> = 56 bytes (CMatrix3x4 Transform, long BoneIndex), hence the
//   0x92492493 / `add edx,esi ; sar edx,5` divide of the pointer difference. Twin of GetNoHelperPoints 0x00A36140.
// Shape: the CRC is a named local (edi, pushed twice); the statistics pointer is re-read from the counted pointer's Data for
//   each call (`mov ecx,[ebx+8]`); End is called before Begin and its result is a named local (esi) -- the one-expression
//   `End(h) - Begin(h)` calls Begin first and keeps the statistics pointer cached in edi.
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a36480 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetNoDummyObjects@C3DMeshObject@@QBEJABVCCharString@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_GRAPHIC_DUMMY_PASS29
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#include "engine/CCRC.h"
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_C3DHELPERPOINT_LAYOUT_PASS27
#define FABLE_RETAIL_C3DMESHSTATS_GENERATORS
#define FABLE_RETAIL_C3DMESHSTATS_INITIALISEFROMFILEDATA
#define FABLE_RETAIL_C3DMESHOBJECT_DUMMY_PAIR_PASS24
#define FABLE_RETAIL_C3DMESHSTATS_DUMMYOBJECTS
#define FABLE_RETAIL_C3DMESHSTATS_DUMMY_RANGE_END_PASS33
#include "engine/C3DMeshStats.h"
#include "engine/C3DMeshObject.h"
long C3DMeshObject::GetNoDummyObjects(const CCharString& name)const {
    unsigned long id=name.GetCRC();
    const std::pair<unsigned long,C3DDummyObject>* last=Mesh->FindDummyObjectsEnd(id);
    return last-Mesh->FindDummyObjectsBegin(id);
}
