// CTCDExperienceOrb::OnCollected(CThing& collector) -- an experience orb is picked up: scale its points by the collector's pickup multiplier, spawn the def's pickup particle effect for that many points at the orb, play the orb's PICKUP_SOUND through the collector's sound player, then kill the orb
// Leaf: ?OnCollected@CTCDExperienceOrb@@QAEXAAVCThing@@@Z
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0077A180, 455 bytes, thiscall `ret 4`. Callers 0x006AD6F0 / 0x007C1991 pass the collecting
//   thing. Ego_r.pdb ?OnCollected@CTCDExperienceOrb@@QAEXAAVCThing@@@Z (the catalog label is right).
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound const 0x004365B0 (PeekTC of interface 0x68, CTCHeroExperience),
//   CTCHeroExperience::GetExperiencePickUpMultiplier() const 0x006D6570, CThing::GetPos() const 0x004C73D0,
//   CTCDParticleEmitter::Create(long, const C3DVector&, bool) 0x006E0880 (static __fastcall), the non-const LowerBound inline
//   (GetTC of interface 0x10, CTCSoundPlayer), CDefClassBase::GetSubDef<CEntitySoundDef>(CDefPointer<const CEntitySoundDef>*)
//   const 0x0065F604, CCharString(const char*, long) 0x0099EBF0 / ~CCharString 0x0099EAE0, CSoundMap::GetPSoundPair 0x0065FBA4,
//   CTCSoundPlayer::PlayAttachedSample(const CSoundPair&, const CSoundInit&, bool, bool, bool) 0x0066B280, CThing::Kill(bool)
//   0x004C9B80; the sound def's release through engine/CDefPointer.h (CResource refcount +4, Delete slot 1).
// Layout: Ego_r.pdb CTCDExperienceOrb: ParentThing +0x04, PDef +0x0C (CDefPointer<const CExperienceDef>), ExperiencePoints +0x10;
//   CExperienceDef PickupParticleEffectsPerExperiencePoints +0x38 (std::map<long, long>, STLport 12 bytes, after
//   OrbCombiningParticleEffect +0x28 and ParticleScalesPerExperiencePoints +0x2C); CThing interface bits +0x20, interface map
//   +0x44, PBaseDef +0x70 (Ego_r +0x80 less the 0x10 the retail CVectorMap saves); CEntitySoundDef SoundMap +0x28.
// B_SOUNDDEF_1 (2026-12-22): the row's own copy of 0x0065F604 is replaced by the shared header's body, so the object emits the pick-any copy its home row emits. The local models the notes above mention are replaced by the shared headers.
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
#define FABLE_RETAIL_CENTITYSOUNDDEF_PASS22_SOUNDMAP
#define FABLE_RETAIL_CSOUNDMAP
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_CENTITYSOUNDDEF_SIZE_BODY
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTCSOUNDPLAYER
#define FABLE_RETAIL_CTCSOUNDPLAYER_PLAYATTACHEDSAMPLE
#define FABLE_RETAIL_CTCDEXPERIENCEORB_PASS22_INITIALACTIVATE
#define FABLE_RETAIL_CEXPERIENCEDEF_PASS22
#define FABLE_RETAIL_CTCHEROEXPERIENCE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_HUD_COMBAT_MULTIPLIER_PASS30
#define FABLE_RETAIL_CSOUNDINIT_INLINE_CTOR_TYPE_LAST
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_STLP_RB_GLOBAL_INCREMENT_SIZE_BODY_PASS27
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CEntitySoundDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CTCSoundPlayer.h"
#include "engine/CSoundInit.h"
#include "engine/CTCHeroExperience.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCDExperienceOrb.h"

// Pick-any: ??E?$_Rb_tree_iterator@U?$pair@$$CBJJ@std@@U?$_Const_traits@U?$pair@$$CBJJ@std@@@2@@std@@QAEAAU01@XZ
//   (home 0x005B16FF): the iterator is expanded in place here; nothing calls the copy this object shows. It is identical to the copy of landed 0x006CF530.
void CTCDExperienceOrb::OnCollected(CThing& collector)
{
    long experience = ExperiencePoints;
    const CTCHeroExperience* hero;
    if (static_cast<const CThing&>(collector).PeekTC(&hero))
        experience *= hero->GetExperiencePickUpMultiplier();
    long effect = 0;
    for (std::map<long, long>::const_iterator it = GetDef().PickupParticleEffectsPerExperiencePoints.begin();
         it != GetDef().PickupParticleEffectsPerExperiencePoints.end(); ++it) {
        if (experience < it->first)
            break;
        effect = it->second;
    }
    CTCDParticleEmitter::Create(effect, GetParentThing().GetPos(), false);
    CDefPointer<const CEntitySoundDef> sound_def;
    CTCSoundPlayer* player;
    if (collector.GetTC(&player)) {
        if (GetParentThing().PeekBaseDef().GetSubDef(&sound_def)) {
            const CSoundPair* pair = sound_def->SoundMap.GetPSoundPair("PICKUP_SOUND");
            if (pair)
                player->PlayAttachedSample(*pair, CSoundInit(), true, false, false);
        }
    }
    GetParentThing().Kill(true);
}
