#define FABLE_RETAIL_STLP_ULONG_LONG_MFIND_SIZE_PASS28
#define FABLE_RETAIL_STLP_TREE_CONSTFIND_NOINLINE
#define FABLE_RETAIL_GUARD_FRAMEUPDATE_PASS29
#define FABLE_RETAIL_SKYBEAM_ORIGINAL
// Leaf: ?FrameUpdate@CTCAICreatureWillPowerIndicator@@UAEXXZ
// Retail: Fable.exe 0x007E0F20, 537 bytes.
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_SET
#define FABLE_RETAIL_STLP_BITSET_INDEX
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_OUTOFLINE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCCOMBAT
#define FABLE_RETAIL_CTCCOMBAT_ISINMELEE
#define FABLE_RETAIL_CCOMBATABILITY
#define FABLE_RETAIL_CCOMBATABILITYDATA
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCCARRYING
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_TYPENAME
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefPointer.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CTCCombat.h"
#include "engine/CTCCarrying.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CMainGameComponent.h"

#include "engine/CTCAICreatureWillPowerIndicator.h"
#include "engine/CRightHandedSet.h"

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

void CTCAICreatureWillPowerIndicator::FrameUpdate()
{
    CTCCombat* ptc_combat = 0;
    if (!GetParentThing().GetTC(&ptc_combat) || !ptc_combat->IsInMelee())
        return;
    if (!PoweredUp) {
        if (Timer <= 1.0f * CMainGameComponent::GetConstantFPS() && !IS_THING_ALIVE(PEmitter) && ShowEffect) {
            CDefPointer<const CSpecialEffectsDef> pspecial_fx(NULL_DEF);
            long fx_index = 0;
            if (GetParentThing().PeekBaseDef().GetSubDef(&pspecial_fx)
                && pspecial_fx->GetEffectFromString("POWER_UP_INDICATOR", fx_index)) {
                C3DVector weapon_pos = GetParentThing().GetPos();
                CRightHandedSet rhs;
                CTCCarrying* ptc_carrying = 0;
                if (GetParentThing().GetTC(&ptc_carrying)) {
                    CThing* pweapon = ptc_carrying->GetThingInPrimarySlot();
                    if (IS_THING_ALIVE(pweapon)) {
                        CThing* pemitter = CTCDParticleEmitter::Create(fx_index, weapon_pos, false);
                        if (pemitter) {
                            PEmitter = pemitter;
                            CTCDParticleEmitter* ptcd_particle_emitter = 0;
                            pemitter->GetTCDriver(&ptcd_particle_emitter);
                            if (pweapon)
                                ptcd_particle_emitter->AttachToThing(*pweapon, 0xc, "weapon_pos_a", 0, 0.0f);
                        }
                    }
                }
            }
        }
        if (Timer <= 0)
            PoweredUp = true;
        else
            --Timer;
    }
}
