// CGameScriptInterface::CreateEffect(const CCharString&, const CScriptThing&, const CCharString&, const CCharString&, bool, bool) const -- an effect that is attached to a thing
// Leaf: ?CreateEffect@CGameScriptInterface@@UBE?AVCScriptThing@@ABVCCharString@@ABV2@00_N2@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0089F910, slot 101 of the class table 0x01260F0C (its one reference).
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_STLP_THING_FILL_EXIT_PASS33
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#include "engine/CGameScriptInterface.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CThing.h"
#include "engine/CTCDParticleEmitter.h"

// The empty handle is built in place at the last return (0x0089F9AF: ??0CBaseClass, the class table, two zero words).
inline CScriptThing::CScriptThing() {}

CScriptThing CGameScriptInterface::CreateEffect(const CCharString& effect_name, const CScriptThing& thing, const CCharString& bone_name,
                                                const CCharString& script_name, bool never_cull, bool always_update) const
{
    if (thing.IsAlive()) {
        CThing* parent = thing.GetPThing();
        CThing* effect = CTCDParticleEmitter::Create(effect_name, parent->GetPos(), false);
        if (effect) {
            CTCDParticleEmitter* emitter;
            if (effect->GetTC(&emitter)) {
                emitter->AttachToThing(*parent, 10, bone_name, 0, 0.0f);
                emitter->SetAlwaysUpdate(always_update);
            }
            return effect->GetScriptThing();
        }
    }
    return CScriptThing();
}
