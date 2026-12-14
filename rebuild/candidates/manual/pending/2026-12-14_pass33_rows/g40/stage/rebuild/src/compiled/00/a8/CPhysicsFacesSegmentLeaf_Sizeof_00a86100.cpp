// CPhysicsFacesSegmentLeaf::Sizeof() const -- the bytes this leaf occupies: its CArray<unsigned short> header plus two bytes per
//   reserved face index (capacity, not size)
// Leaf: ?Sizeof@CPhysicsFacesSegmentLeaf@@MBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A86100, 13 bytes: `mov eax,[ecx+0Ch] ; sub eax,[ecx+4] ; sar eax,1 ; lea eax,[eax+eax+0Ch] ; ret`.
// Identity (two sources): Ego_r.pdb ?Sizeof@CPhysicsFacesSegmentLeaf@@MBEJXZ (protected virtual, Ego_r 0x00C09910); retail vftable
//   0x0129DEA4 (RTTI .?AVCPhysicsFacesSegmentLeaf@@) slot 1 = 0x00A86100, the slot engine/CPhysicsFacesSegmentLeaf.h declares as Sizeof.
// Pass 33 rows kit g40 (2026-12-14): respelt from the stand-in free function ?CPhysicsFacesSegmentLeaf_Sizeof@@YIHPAUS@@@Z (a row-local
//   struct S) onto the shared header. The body is the header's FABLE_RETAIL_FACE_LEAF_MEMBERS_PASS33 inline definition, the one Codex
//   pass 33 row 0x00A86B10 (the leaf constructor, which emits the vftable) also emits, so this row emits it as the same pick-any COMDAT
//   (a strong definition here would be an LNK2005 against that row). Was: the stand-in body (6 lines).
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_FACE_LEAF_MEMBERS_PASS33
#define FABLE_RETAIL_CPHYSICSFACESSEGMENTLEAF_VIRTUAL_MODEL
#define FABLE_RETAIL_PHYSICS_FACE_SEGMENT_CONSTRUCTORS_PASS32
#define FABLE_RETAIL_FACE_LEAF_CTOR_PASS33
#include "engine/CArray.h"
#include "engine/CPhysicsFacesSegmentLeaf.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared inline body out of line as a pick-any COMDAT (retail
// 0x00A86100 is that out-of-line copy). Sizeof is a protected virtual, so a derived helper names it with a qualified (non-virtual)
// call; taking its address would name the vcall thunk instead. Internal to this TU; never called.
struct SizeofOwner : CPhysicsFacesSegmentLeaf {
    long Reference() const;
};
long SizeofOwner::Reference() const { return CPhysicsFacesSegmentLeaf::Sizeof(); }
}
