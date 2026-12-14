// C3DMeshObject::HasDummyObject(const CCharString& name) const -- false without mesh statistics, else ask them for the name's CRC (C3DMeshStats::HasDummyObject @ 0x00A2EA60)
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A36430, 66 bytes (+ int3 padding), `ret 4`.
// Identity: Ego_r.pdb `?HasDummyObject@C3DMeshObject@@QBE_NABVCCharString@@@Z`; callers 0x004C0A53 / 0x004C0E1C (the graphic
//   appearance). The catalog's "HasDummyObject_Wrapper" is descriptive. Sibling of the landed HasHelperPoint 0x00A36100
//   (which has no null test).
// Callees: CRC Calc @ 0x004014A0 (`__fastcall(seed 0, chars, length)`), C3DMeshStats::HasDummyObject(unsigned long) const
//   @ 0x00A2EA60 (landed, returns the engine's byte flag), the empty literal 0x0129AAF4 for a null string.
// Layout (Ego_r.pdb C3DMeshObject, 0x78): vptr +0, MeshInfo +4, Mesh = CCountedPointer<const C3DMeshStats> +8 (Data, Info).
// Shape: the statistics pointer is read once into esi and null-tested first; the call is the `if` body and `return false` the fall-through, which VC places at the end (`xor al,al`); the CCharString
//   accessors are inlined length-first (call arguments evaluate right to left).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/00509a20/respell/00a36430 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?HasDummyObject@C3DMeshObject@@QBE_NABVCCharString@@@Z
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
#include "engine/C3DMeshStats.h"
#include "engine/C3DMeshObject.h"
bool C3DMeshObject::HasDummyObject(const CCharString& name)const {
    const C3DMeshStats* stats=Mesh.Get();
    if(stats)return stats->HasDummyObject(name.GetCRC());
    return false;
}
