// CTCWillLightning::CLightningBeam::`scalar deleting destructor'(unsigned int flags) -- the destructor 0x007A0770, then operator delete when bit 0 of the flags is set; returns this
// Leaf: ??_GCLightningBeam@CTCWillLightning@@QAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007A40B0, 30 bytes, thiscall, `ret 4`. Non-virtual form (the class has no vftable slot for it); compiler-generated.
// Name: FableWin.pdb has this spelling (object debug/tc_will_lightning.obj, symbol 107); one PDB set is enough.
// Callees: ??1CLightningBeam@CTCWillLightning@@QAE@XZ 0x007A0770, operator delete 0x00BFE9BC.
// Was the stand-in ?CLandscapeBackgroundPatch_vector_deleting_destructor@@YIPAXPAVCLandscapeBackgroundPatch@@HI@Z.
// Fidelity: the helper below is scaffolding, not retail: it destroys an object, so that VC7.1 emits the deleting destructor as a pick-any COMDAT. Never called.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCWILLLIGHTNING_CLASS
#define FABLE_RETAIL_CTCWILLLIGHTNING_BEAM_DTOR_DECL
#include "engine/CCountedPointer.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCWillLightning.h"

namespace {
void EmitCLightningBeamDeletingDestructor(CTCWillLightning::CLightningBeam* p)
{
    p->~CLightningBeam();
}
}
