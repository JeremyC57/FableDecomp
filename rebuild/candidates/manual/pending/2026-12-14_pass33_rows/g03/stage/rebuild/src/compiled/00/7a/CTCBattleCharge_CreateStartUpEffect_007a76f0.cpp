#define FABLE_RETAIL_DEFINITION_INDEX_OWNER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_CTOR_SETSTRING
#define FABLE_RETAIL_CSYMBOLMAP
#define FABLE_RETAIL_CSYMBOLMAP_ADDSYMBOLDIRTY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFCLASSBASE_SETASTEMPLATE
#define FABLE_RETAIL_CDEFPOINTER_POINTER_CTOR_ADOPT
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATEDEF
#define FABLE_RETAIL_CDEFINITIONMANAGER_INSTANTIATESUBDEF
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_STLP_ULONG_LONG_MFIND_SIZE_PASS28
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_NOINLINE
#ifndef FABLE_TEST_BATTLE_CHARGE_MODEL
// CTCBattleCharge::CreateStartUpEffect() -- set up battle charge particles and sound.
// Leaf: ?CreateStartUpEffect@CTCBattleCharge@@AAEXXZ
// Retail: 0x007A76F0, 1239 bytes, thiscall.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_GFDEBUGDYNAMICCAST
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_CTCBATTLECHARGE_STARTUP_PASS24
#define FABLE_RETAIL_CSPECIALABILITIESBATTLECHARGEDEF_STARTUP_PASS24
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_STLP_BITSET_INDEX
#include "rebuild_abi.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/ThingAlive.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCBattleCharge.h"
#include "engine/_quarantine/CSpecialAbilitiesBattleChargeDef.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"

#define FABLE_RETAIL_POINTER_ACCESS_PASS33
#include "engine/CBaseIntelligentPointerAccess.h"
extern const unsigned long CRC32TAB[256];
inline __declspec(noinline) unsigned long FABLE_FASTCALL CCRC::Calc(unsigned long seed,const void* data,unsigned long count)
{
    const unsigned char* bytes=static_cast<const unsigned char*>(data);
    if (!count) return seed;
    for(unsigned long i=0;i<count;++i) {
        unsigned long index=bytes[i]^(seed&0xff);
        seed>>=8;
        seed^=CRC32TAB[index];
    }
    return seed;
}



#endif

void CTCBattleCharge::CreateStartUpEffect()
{
    CThingCreatureBase& parent_creature = *GFDebugDynamicCast(&GetParentThing(), (CThingCreatureBase*)0);
    parent_creature.MakeNoise("SIMPLE_NOISE");
    CDefPointer<const CSpecialEffectsDef> pspecial_effects;
    long effect = 0;
    if (PDef->GetSubDef(&pspecial_effects)) {
        C3DVector movement_direction;
        if (DirectionOverride && !IsZTargetting)
            movement_direction = DirectionOverrideVector;
        else if (IS_THING_ALIVE(PTarget))
            movement_direction = PTarget->GetPos() - parent_creature.GetPos();
        else
            movement_direction = parent_creature.GetPhysicsTC()->GetFacingVector();
        CRightHandedSet rhset(C3DVector(0.0f, 0.0f, 1.0f), movement_direction);
        CCharString shield_effect_name("SHIELD_EFFECT_01");
        switch (SpellLevel) {
        case 1: shield_effect_name = "SHIELD_EFFECT_02"; break;
        case 2: shield_effect_name = "SHIELD_EFFECT_03"; break;
        case 3: shield_effect_name = "SHIELD_EFFECT_04"; break;
        }
        if (pspecial_effects->GetEffectFromString(shield_effect_name, effect)) {
            ShieldEffect = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(effect, parent_creature.GetPos(), false));
            if (IS_THING_ALIVE(ShieldEffect)) {
                CTCDParticleEmitter* ptc_emitter = 0;
                ShieldEffect->GetTC(&ptc_emitter);
                ptc_emitter->AttachToThing(parent_creature, 0x28, "", 0, 0.0f);
                ptc_emitter->SetEmitterOrientation(rhset);
                ptc_emitter->SetAlwaysUpdate(true);
            }
        }
        if (pspecial_effects->GetEffectFromString("LEFT_FEET_EFFECT", effect)) {
            LeftFeetEffect = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(effect, GetParentThing().GetPos(), false));
            if (IS_THING_ALIVE(LeftFeetEffect)) {
                CTCDParticleEmitter* ptc_emitter = 0;
                LeftFeetEffect->GetTC(&ptc_emitter);
                ptc_emitter->AttachToThing(parent_creature, 8, "", 0, 0.0f);
                ptc_emitter->SetEmitterOrientation(rhset);
                ptc_emitter->SetAlwaysUpdate(true);
            }
        }
        if (pspecial_effects->GetEffectFromString("RIGHT_FEET_EFFECT", effect)) {
            RightFeetEffect = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(effect, GetParentThing().GetPos(), false));
            if (IS_THING_ALIVE(RightFeetEffect)) {
                CTCDParticleEmitter* ptc_emitter = 0;
                RightFeetEffect->GetTC(&ptc_emitter);
                ptc_emitter->AttachToThing(parent_creature, 8, "", 0, 0.0f);
                ptc_emitter->SetEmitterOrientation(rhset);
                ptc_emitter->SetAlwaysUpdate(true);
            }
        }
    }
}
