// CTCCameraPointScripted::EditSetThingForEditorSetThing() -- catalog label; the body returns a copy of the C3DVector member at +0xd4 by value
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
//
// Retail 0x006E1B10, 33 bytes (`ret 4`: the hidden result pointer is the only stack argument and is
// returned in eax). No callees. Called from CParticleEmitter::IsVisible (0x00AED2F0), so the
// camera-point label is propagated over an unrelated body; the owner is modelled as
// NParticleEngine::CParticleEmitter with the vector at +0xd4 (named descriptively).
// Shape: `return C3DVector(Position.X, Position.Y, Position.Z);` -- the (x, y, z) value constructor
// with its arguments evaluated right to left: Z and Y go through the FPU (`fld [ecx+0DCh] ;
// fld [ecx+0D8h]`), X is an integer move, then Y, X, Z are stored into the hidden result. A plain
// `return Position;` through the memberwise copy constructor is three integer moves (33v33).
//
// Body ported onto the shared headers from the Codex pass 33 unit rows/004a1cb0/respell/006e1b10 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Flags: /O2 /Oy /W3
// Leaf: ?GetCurrentPos@CParticleEmitter@NParticleEngine@@QBE?AVC3DVector@@XZ
#define FABLE_RETAIL_PARTICLE_EMITTER_CURRENT_POS
#define FABLE_RETAIL_KEYFRAME_MATRIX_ROWS_PASS29
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVEPREPAREINFO_INTERPOLATE
#define FABLE_RETAIL_CPARTICLEEMITTERMANAGER_PREPAREPRIMITIVES_PASS24
#define FABLE_RETAIL_EMITTER_MANAGER_PREPARE_PASS32
#define FABLE_RETAIL_STLP_LIST_CLEAR_NOINLINE
#include "engine/CEnginePrimitivePrepareInfo.h"
#include "engine/CParticleEmitter.h"

C3DVector NParticleEngine::CParticleEmitter::GetCurrentPos() const
{
    return Transform.GetTranslation();
}
