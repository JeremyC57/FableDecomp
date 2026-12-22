// CRandomAppearanceMorph::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x00675B10, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCRandomAppearanceMorph@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00675BC0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/creature_def.obj, symbol 88); one PDB set is enough. No other deleting destructor calls that
//   destructor.
// Callees: ??1CRandomAppearanceMorph@@QAE@XZ 0x00675B10, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL
#define FABLE_RETAIL_CRANDOMAPPEARANCEMORPH_DTOR_DECL
#include "stlport/fable_map.h"
#include "engine/CRandomAppearanceMorph.h"

namespace {
void EmitCRandomAppearanceMorphDeletingDestructor(CRandomAppearanceMorph* p)
{
    p->~CRandomAppearanceMorph();
}
}
