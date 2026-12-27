// NCreatureMode::CModeGuildmasterPowerUpShield::FrameUpdate() -- the lightning beams run from between the guildmaster's hands to the guards; when the time is over or no helper lives, the release action starts
// Leaf: ?FrameUpdate@CModeGuildmasterPowerUpShield@NCreatureMode@@UAEXXZ
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x008E20F0, 1019 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCCreatureModeManager::CModeBase::FrameUpdate 0x0073AC50, CCharString::CCharString 0x0099EBF0, NGraphicAppearance::CTCGraphicAppearance::GetHelperPoint
//   0x004C0560, CCharString::~CCharString 0x0099EAE0, CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::GetPos 0x004C73D0, CCRC::Calc 0x004014A0,
//   CBaseClass::CBaseClass 0x0099A2D0, CTCDParticleEmitter::SetEmitterUpdateParameters 0x006E11A0, CThing::Kill 0x004C9B80, CTCBoss::CountLivingHelpers 0x007AEEC0,
//   CCombatActionBase::GetSoundPair 0x008561A0, CCombatActionBase::CCombatActionBase 0x00858030, CThingCreatureBase::SetCurrentAction 0x006644F0,
//   CCombatActionBase::~CCombatActionBase 0x0062E900.
// Class tables: 0x0125FFDC, 0x01286B04.
// Unit: the file also has 0x008E48D0, as in Fable.exe.
// Compiled with /Gr: Fable.exe calls STLport's __uninitialized_copy 0x00768FC0 in the vector's _M_insert_overflow 0x0076ADA0 with arguments in ecx and edx; STLport gives this function no calling convention.
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_VT_CCOMBATACTION_GUILDMASTER_FOLLOWERSRELEASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_FOCAL
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CTCBOSS_LIVINGHELPERS
#define FABLE_RETAIL_CVECTORMAP_INSERT
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#include <string.h>
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCRC.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CCombatAction_Guildmaster_FollowersRelease.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NParticleEngine_CParticleUpdateParameters.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CTCBoss.h"
#include "engine/CThingAICreature.h"
#include "engine/NCreatureMode_CModeGuildmasterPowerUpShield.h"

void NCreatureMode::CModeGuildmasterPowerUpShield::FrameUpdate()
{
    CModeBase::FrameUpdate();
    --Timer;
    // the beams start between the guildmaster's hands
    C3DVector leftHand;
    ParentThing.GetTCGraphicAppearance()->GetHelperPoint("weapon_pos_left_hand", 0, 0, leftHand, 1.0f);
    C3DVector rightHand;
    ParentThing.GetTCGraphicAppearance()->GetHelperPoint("weapon_pos_right_hand", 0, 0, rightHand, 1.0f);
    C3DVector centre = (leftHand + rightHand) * 0.5f;
    long count = Guards.size();
    for (long i = 0; i < count; ++i) {
        if (IS_THING_ALIVE(LightningBeamParticleEmitters[i])) {
            if (IS_THING_ALIVE(Guards[i])) {
                // the beam ends 1.75 above its guard
                C3DVector end = Guards[i]->GetPos();
                end.Z = Guards[i]->GetPos().Z + 1.75f;
                CTCDParticleEmitter* emitter = 0;
                LightningBeamParticleEmitters[i]->GetTC(&emitter);
                std::pair<unsigned long, C3DVector> startParam(CCRC::Calc(0, "LIGHTNING_START", strlen("LIGHTNING_START")), centre);
                std::pair<unsigned long, C3DVector> endParam(CCRC::Calc(0, "LIGHTNING_END", strlen("LIGHTNING_END")), end);
                NParticleEngine::CParticleUpdateParameters<unsigned long, unsigned long> parameters;
                parameters.VectorParams.Insert(startParam);
                parameters.VectorParams.Insert(endParam);
                parameters.Update();
                emitter->SetEmitterUpdateParameters(parameters);
            } else {
                LightningBeamParticleEmitters[i]->Kill(true);
            }
        }
    }
    CTCBoss* boss;
    ParentThing.GetTC(&boss);
    if (Timer <= 0 || boss->CountLivingHelpers() == 0) {
        CThingCreatureBase& creature = static_cast<CThingCreatureBase&>(ParentThing);
        creature.SetCurrentAction(CCombatAction_Guildmaster_ShieldFollowersRelease(creature));
    }
}