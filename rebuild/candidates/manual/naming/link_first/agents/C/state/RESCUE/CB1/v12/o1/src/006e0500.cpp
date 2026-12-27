// CTCDParticleEmitter::SetEmitterPosition(const C3DVector&) -- moves the emitter without interpolation; without an emitter its thing is moved
// Leaf: ?SetEmitterPosition@CTCDParticleEmitter@@QAEXABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E0500, thiscall, `ret 4`. Names: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CBaseClass::CBaseClass 0x0099A2D0, ~CBaseClass 0x0099A2E0,
// NParticleEngine::CParticleEmitter::SetPosition 0x00AEDDC0, CTCPhysicsBase::ResetPosition (slot 31). Class table stored: C3DPositionInterpolator 0x0123981C.
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CPARTICLEEMITTER_STARTFRAME_PASS23
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_BASE
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_IMPLICIT_DTOR
#define FABLE_RETAIL_C3DPOSITIONINTERPOLATOR_CTOR_INLINE
#define FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
#include "engine/ETCInterfaceType.h"
#include "engine/CParticleEmitter.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"

void CTCDParticleEmitter::SetEmitterPosition(const C3DVector& position)
{
    if (PEmitter.Get())
        PEmitter.Get()->SetPosition(C3DPositionInterpolator(position, position));
    else
        ParentThing->GetPhysicsTC()->ResetPosition(position);
}
