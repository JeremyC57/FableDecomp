// CTCDParticleEmitter::AttachToThing(CThing& thing, long flags, const CCharString& posName, long posIndex, float offset) -- attach the emitter to a thing: clear the old attachment, record the flags/bone name/index/offset and the thing pointer, drop the emitter's thing from the thing's dependents, place the emitter, play the thing's "PARTICLE_<EMITTER NAME>" sound criteria when its entity sound def names one, and keep the emitter always updating when the thing ignores bullet time
// Leaf: ?AttachToThing@CTCDParticleEmitter@@QAEXAAVCThing@@JABVCCharString@@JM@Z
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E0BE0, 449 bytes, `ret 14h`.
// Callees: CTCDParticleEmitter::ClearAttachments 0x006E0AF0, CCharString::operator=(const CCharString&) 0x0099EFB0,
//   CBaseIntelligentPointer() 0x00A01B10 / GetPItem 0x00A01B50 / SetPItem 0x00A01B90 / ~CBaseIntelligentPointer 0x00A01C10
//   (CIntelligentPointer<CThing> vtable 0x01238C6C), CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound 0x0040F020,
//   CTCDependentThings::RemoveDependentThing(CThing*) 0x0071A940 (interface 0xd8; descriptive, AddDependentThing is
//   0x0071A8F0), CTCDParticleEmitter::UpdateEmitterThingAttachment(bool, float) 0x006DFFB0, CDefClassBase::GetSubDef
//   0x0065F604 (the CEntitySoundDef instantiation, as the landed 0x0066B1D0), CCharString::operator!=(const char*)
//   0x0099E960 ("" 0x0122D70E), CCharString::ToUpper 0x0099EE20, operator+(const char*, const CCharString&) 0x0099F690
//   (__fastcall, "PARTICLE_" 0x0125FFA4), ~CCharString 0x0099EAE0, CTCSoundPlayer::PlaySound 0x0066BD00 (interface 0x10),
//   CThing::IsAffectedByBulletTime 0x004C9920.
// Layout: Ego_r.pdb CTCDParticleEmitter (PEmitter +0x14, PAttachedToThing +0x1c, AttachmentFlags +0x24,
//   AttachmentPosName +0x28, AttachmentPosIndex +0x2c, FloatOffset +0x30, AttachedToThing/AlwaysUpdate +0x45 bits 0/1);
//   CParticleEmitter (Ego_r - 0xc): AlwaysUpdate +0x44 bit 4, Name +0x140; CEntitySoundDef SoundIdentifier +0x48.
// Shape: the attachment is assigned through a CIntelligentPointer<CThing> temporary and the inline operator=; the
//   dependents lookup is the if-form GetInterface (as the landed ClearAttachments 0x006E0AF0) and the sound lookup the
//   one-ternary form, both over a same-TU LowerBound body; GetSubDef has a same-TU out-only stand-in (the def is cached in
//   ebp and reloaded from its slot); the emitter name is reached through a named emitter pointer; SetAlwaysUpdate(true)
//   is inline with one GetPItem.
// B_SOUNDDEF_1 (2026-12-22): the row-local stand-ins the notes above mention are replaced by the shared headers; 0x0065F604 and 0x0071A940 are called under the home rows' own names.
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
