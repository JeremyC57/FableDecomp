// CTCSoundPlayer::PlayAttachedSoundEvent(const CCharString& eventName, bool flag, bool loop, bool attached) -- play the attached sound named "<entity sound identifier>;<event>" (just the event when the thing has no entity sound def)
// Leaf: ?PlayAttachedSoundEvent@CTCSoundPlayer@@QAEKABVCCharString@@_N11@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066B1D0, 163 bytes (`ret 10h`).
// Signature: Ego_r.pdb `?PlayAttachedSoundEvent@CTCSoundPlayer@@QAEKABVCCharString@@_N11@Z` (three bools; the earlier
// `CSoundInit*, long, long` parameter list was wrong -- FINDINGS chunk 383); the bools are forwarded as whole argument slots
// to the landed private CTCSoundPlayer::InternalPlaySoundEvent(CASoundBank&, const CCharString&, bool, bool, bool, long)
// @ 0x0066B120 (Ego_r.pdb `...AAEKAAVCASoundBank@@ABVCCharString@@_N22J@Z`) with -1, after CThing::GetSampleBank() const
// @ 0x004C7A80 (PDB name, as the landed 0x0066B120 / 0x0066BD00 declare it).
// Callees: CCharString() @ 0x0099E4B0 / ~CCharString @ 0x0099EAE0, CDefClassBase::GetSubDef<CEntitySoundDef>(CDefPointer<const CEntitySoundDef>*) const @ 0x0065F604
// (the 'CEntitySoundDef' instantiation), CCharString::operator+=(const CCharString&) @ 0x0099F0A0, operator+=(const char*)
// @ 0x0099F100 (";" @ 0x0123542C), CThing::GetSampleBank() const @ 0x004C7A80 (`this` unused: [[0x013B8A1C]+0x1c]+0x10;
// manifest "CAnimateThing::GetMeshBank" is propagated), InternalPlaySoundEvent @ 0x0066B120 (bank, name, then the three
// forwarded bools and -1); the def's virtual slot 1.
// Layout: CThing PDef +0x70; CEntitySoundDef SoundIdentifier (CCharString) +0x48 (Ego_r.pdb +0x50 less the 8 bytes of the
// sound map's retail containers).
// Shape: the original statements over the shared headers: the sub def's visible size-mode body (never expanded) tells VC7.1 that the callee only writes its out slot, so
// the def is read once and released before the name; the owner is read into a local before the player call.
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_MOREACCESS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY
#include "engine/CDefClassBase_GetSubDef.h"
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYATTACHEDSOUNDEVENT
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYALLSOUNDEVENTS
#include "engine/CTCSoundPlayer.h"

unsigned long CTCSoundPlayer::PlayAttachedSoundEvent(const CCharString& eventName, bool flag, bool loop, bool attached)
{
    CCharString name;
    CDefPointer<const CEntitySoundDef> sound_def;
    if (ParentThing->PeekBaseDef().GetSubDef(&sound_def)) {
        name += sound_def->SoundIdentifier;
        name += ";";
    }
    name += eventName;
    CThing* thing = ParentThing;
    return InternalPlaySoundEvent(thing->GetSampleBank(), name, flag, loop, attached, -1);
}
