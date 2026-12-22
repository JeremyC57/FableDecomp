// Leaf: ?AttachToThing@CTCDParticleEmitter@@QAEXAAVCThing@@JABVCCharString@@JM@Z
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CPARTICLEEMITTER
#define FABLE_RETAIL_CPARTICLEEMITTER_INTERPOLATE
#define FABLE_RETAIL_EMITTER_NAME_PASS33
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CCHARSTRING_GETASUPPERCASE
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_SETALWAYSUPDATE_VISIBLE
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CTCParticleAttachmentTracker.h"
#include "engine/CParticleEmitter.h"
#include "engine/CTCDParticleEmitter.h"

void CTCDParticleEmitter::AttachToThing(CThing& thing, long flags, const CCharString& pos_name, long pos_index, float offset)
{
    ClearAttachments();
    AttachedToThing = true;
    AttachmentFlags = flags;
    AttachmentPosName = pos_name;
    AttachmentPosIndex = pos_index;
    PAttachedToThing = CIntelligentPointer<CThing>(&thing);
    FloatOffset = offset;
    CTCParticleAttachmentTracker* tracker;
    if (thing.GetTC(&tracker))
        tracker->SetParticleAsAttached(*ParentThing);
    UpdateEmitterThingAttachment(true, 1.0f);
    CDefPointer<const CEntitySoundDef> def;
    if (thing.PeekBaseDef().GetSubDef(&def) && def->SoundIdentifier != "") {
        if (PEmitter.Get()) {
            CCharString criteria = "PARTICLE_" + PEmitter->GetName().GetAsUpperCase();
            CTCSoundPlayer* sound;
            if (thing.GetTC(&sound))
                sound->PlayAttachedCriteria(criteria, true, false, false, -1);
        }
    }
    if (!thing.IsAffectedByBulletTime())
        SetAlwaysUpdate(true);
}
