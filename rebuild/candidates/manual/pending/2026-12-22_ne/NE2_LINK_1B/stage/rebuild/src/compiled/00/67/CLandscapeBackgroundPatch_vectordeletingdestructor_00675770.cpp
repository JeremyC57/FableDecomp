// CArray<CRandomAppearanceMorph::CBodyPartMesh>::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x006755A0, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_G?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00675770, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/creature_def.obj, symbol 483); one PDB set is enough. No PDB set has a ??_G of the vector.
// Callees: ??1?$vector@VCBodyPartMesh@CRandomAppearanceMorph@@V?$allocator@VCBodyPartMesh@CRandomAppearanceMorph@@@std@@@std@@QAE@XZ 0x006755A0, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// ~CArray adds nothing to ~vector and is inline here, so the call is the vector's out-of-line destructor; retail also keeps two unreferenced wrapper-level thunks
//   `jmp 0x006755A0` at 0x00675720 / 0x006757F0.
// Pick-any: ??1?$CArray@VCBodyPartMesh@CRandomAppearanceMorph@@@@QAE@XZ (the wrapper level over ~vector, inlined at every call here; VC7.1 still emits a copy, nothing refers to it. The landed 0x00675B10 emits the same).
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_map.h"
#include "engine/CRandomAppearanceMorph.h"
typedef CArray<CRandomAppearanceMorph::CBodyPartMesh> TSelf;

namespace {
void EmitDeletingDestructor(TSelf* p)
{
    p->~TSelf();
}
}
