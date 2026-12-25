// CTCSkeletalMorph::CTCSkeletalMorph(CThing& thing) -- CTCBase(thing), unchanged, empty Morphs array, then PSkeletalMorph takes a new C3DSkeletalMorph
// Leaf: ??0CTCSkeletalMorph@@QAE@AAVCThing@@@Z
// Name fix (NF93, round 8, q11269): the header comment spelled the parameter CThing*; Ego_r.pdb 0x0078DC70 / FableWin.pdb ??0CTCSkeletalMorph@@QAE@AAVCThing@@@Z
//   take CThing& (the code and leaf already did). Comment only.
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCSkeletalMorph@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe 0x007865E0, 96 bytes (`ret 4`). Vtable 0x0126B6F4 = CTCSkeletalMorph (rtti-vtables).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, operator new @ 0x00BFEA1A (0x18 bytes), C3DSkeletalMorph::
// C3DSkeletalMorph() @ 0x00A44E80, CCountedPointer<C3DSkeletalMorph>::Reset(C3DSkeletalMorph*) @ 0x00786BF0 (manifest
// "CCountedPointer<CIPhysicsFacesSegmentBase const>::Reset", byte twin).
// Layout = Ego_r.pdb CTCSkeletalMorph (0x28): Changed +0x0C, Morphs (CArray<CSkeletalMorph>, retail 12 bytes) +0x10,
// PSkeletalMorph (CCountedPointer<C3DSkeletalMorph>: Data, Info) +0x1C.
// Shape: one shared zero register (ebx) for every init-list zero; the CArray as STLport _Vector_base with the
// _STLP_alloc_proxy end member; the new-expression's null test feeds Reset.
// Class: engine/CTCSkeletalMorph.h, which declares every virtual function: the object now carries the whole class table 0x0126B6F4.
// The destructor (written by hand in all three PDB records) has no address of its own in Fable.exe: retail expands it in the deleting destructor 0x007874C0.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCSKELETALMORPH_ELEMENT
#define FABLE_RETAIL_TC_SKELETAL_MORPH_LIFETIME_PASS33
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_VT_CTCSKELETALMORPH
#include "engine/CTCSkeletalMorph.h"
namespace std {
template<> vector<CTCSkeletalMorph::CSkeletalMorph>::~vector();   // 0x00787340
}
#include "engine/C3DSkeletalMorph.h"

CTCSkeletalMorph::CTCSkeletalMorph(CThing& thing)
    : CTCBase(thing), Changed(false)
{
    PSkeletalMorph.Reset(new C3DSkeletalMorph);
}

inline CTCSkeletalMorph::~CTCSkeletalMorph()
{
}
