// Flags: /O2 /Oy /W3
// Leaf: ?AttachToThing@CTCDParticleEmitter@@QAEXAAVCThing@@JABVCCharString@@JM@Z
#define FABLE_RETAIL_EMITTER_NAME_PASS33
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETASUPPERCASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_INTERPOLATE
#define FABLE_RETAIL_CTCSOUNDPLAYER
#include "fable_compiler.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CParticleEmitter.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCParticleAttachmentTracker.h"
void CTCDParticleEmitter::AttachToThing(CThing& thing, long flags, const CCharString& posName, long posIndex, float offset)
{
    ClearAttachments();
    AttachedToThing = true;
    AttachmentFlags = flags;
    AttachmentPosName = posName;
    AttachmentPosIndex = posIndex;
    PAttachedToThing = CIntelligentPointer<CThing>(&thing);
    FloatOffset = offset;
    CTCParticleAttachmentTracker* tracker;
    if (thing.GetTC(&tracker))
        tracker->SetParticleAsAttached(GetParentThing());
    UpdateEmitterThingAttachment(true, 1.0f);
    CDefPointer<const CEntitySoundDef> soundDef;
    if (thing.PeekBaseDef().GetSubDef(&soundDef) && soundDef->SoundIdentifier != "") {
        if (PEmitter.Get()) {
            NParticleEngine::CParticleEmitter* emitter = PEmitter.Get();
            CCharString criteria = "PARTICLE_" + emitter->GetName().GetAsUpperCase();
            CTCSoundPlayer* sound;
            if (thing.GetTC(&sound))
                sound->PlayAttachedCriteria(criteria, 1, 0, 0, -1);
        }
    }
    if (!thing.IsAffectedByBulletTime()) {
        AlwaysUpdate = true;
        NParticleEngine::CParticleEmitter* emitter = PEmitter.Get();
        if (emitter)
            emitter->SetAlwaysUpdate(true);
    }
}
