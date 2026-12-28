// CGameScriptInterface::CreateEffect(const CCharString&, const C3DVector&, const CCharString&, float, bool, bool) const -- an effect at a position, turned by an angle
// Leaf: ?CreateEffect@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@ABVC3DVector@@0M_N2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089F9E0, slot 100 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_GETRIGHT_OUTOFLINE
#define FABLE_RETAIL_CRIGHTHANDEDSET_ROTATE
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CRightHandedSet.h"
#include "engine/CTCDParticleEmitter.h"

// The empty handle is built in place at the last return (0x0089FA73: ??0CBaseClass, the class table, two zero words).
inline CScriptThing::CScriptThing() {}

CScriptThing CGameScriptInterface::CreateEffect(const CCharString& effect_name, const C3DVector& pos, const CCharString& script_name,
                                                float angle, bool never_cull, bool always_update) const
{
    CThing* effect = CTCDParticleEmitter::Create(effect_name, pos, false);
    CTCDParticleEmitter* emitter;
    if (effect && effect->GetTCDriver(&emitter)) {
        CRightHandedSet orientation;
        orientation.Rotate(orientation.GetUp(), angle);
        emitter->SetEmitterOrientation(orientation);
        emitter->SetAlwaysUpdate(always_update);
        return effect->GetScriptThing();
    }
    return CScriptThing();
}
