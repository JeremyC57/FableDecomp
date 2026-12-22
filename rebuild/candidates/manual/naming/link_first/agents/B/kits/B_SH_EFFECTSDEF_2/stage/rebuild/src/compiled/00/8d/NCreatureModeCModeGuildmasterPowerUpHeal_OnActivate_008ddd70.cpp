// NCreatureMode::CModeGuildmasterPowerUpHeal::OnActivate() -- stand-mode activation; suspend a player's animation; for every live guild bodyguard within 20 units of the guildmaster play the HEAL effect (attached through its particle emitter) and make sure the guildmaster has a CTCHealLife component
// Leaf: ?OnActivate@CModeGuildmasterPowerUpHeal@NCreatureMode@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DDD70, 565 bytes (`ret`).
// Callees: CModeStandBase::OnActivate @ 0x008621A0, CThingAICreature::SuspendAI @ 0x00833A10, CCharString(const char*, long)
//   @ 0x0099EBF0 / ~CCharString @ 0x0099EAE0, CGameDefinitionManager::Get @ 0x0044C6B0, CDefinitionManager::GetDefGlobalIndexFromName
//   @ 0x009AD410, CThing::GetPos @ 0x004C73D0, __ftol2 @ 0x00BFEA70, CModeBase::GetWorld @ 0x0073A680 (labelled
//   "CViewBase::GetDisplayEngine"), CThingSearchTools::GetAllThingsInRoughArea<..., CThingFilter_HasDefGlobalIndex> @ 0x008E3EB0,
//   CDefClassBase::GetSubDef<CSpecialEffectsDef> @ 0x00669580, CSpecialEffectsDef::GetEffectFromString @ 0x00669D30, the special-effect Create @ 0x006E0880,
//   CTCDParticleEmitter::AttachToThing @ 0x006E0BE0, CThing::AddTC @ 0x004C9D60, CTCHealLife state setter @ 0x007C3EA0 (`[ecx+18h] = arg`;
//   labelled "CObservable::AddExclusiveObserver"), free @ 0x00BFEA14 (the vector buffer).
// Data: "CREATURE_GUILDMASTER_BODYGUARD" 0x01285C70, "HEAL" 0x01280BA4, "" 0x0122D70E, "CTCHealLife" 0x0123D19C.
// Model: the shared engine headers with their opt-ins; no local model.
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTHING_GETTCDRIVER
#define FABLE_RETAIL_CTCHEALLIFE_SETAICAST
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_DELETES
#define FABLE_RETAIL_SKYBEAM_ORIGINAL
#define FABLE_RETAIL_CSPECIALEFFECTSDEF_GETEFFECT_BODY
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE_DRAINED
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_PARENTTHING
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#include <string.h>
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingBaseDef.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CWorld.h"
class CTCMapwho;   // forward declaration the default CTCMapwho.h path needs before NThingMap::CMapwhoNode
class CTCMapwho;   // the default CTCMapwho.h path needs it before NThingMap::CMapwhoNode
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingFilter_HasDefGlobalIndex.h"
#include "engine/C2DBoxI.h"
#include "engine/CMainGameComponent.h"
#include "engine/CTCHealLife.h"
#include "engine/NCreatureMode_CModeGuildmasterPowerUpHeal.h"

void NCreatureMode::CModeGuildmasterPowerUpHeal::OnActivate()
{
    CModeStandBase::OnActivate();
    if (GetParentThing().GetType() == 1) {
        CThingAICreature* p_ai_creature = static_cast<CThingAICreature*>(&GetParentThing());
        p_ai_creature->SuspendAI(true, this);
    }
    std::vector<CThingAICreature*> guards;
    long guard_def_index = CGameDefinitionManager::Get().GetDefGlobalIndexFromName("CREATURE_GUILDMASTER_BODYGUARD");
    GetWorld().GetThingSearchTools().GetAllThingsInRoughArea<CThingAICreature>(C2DBoxI(GetParentThing().GetPos().ToC2DCoordI(), 20),
        CThingFilter_HasDefGlobalIndex(guard_def_index), guards);
    for (unsigned long i = 0; i < guards.size(); ++i) {
        if (IS_THING_ALIVE(guards[i])) {
            CDefPointer<const CSpecialEffectsDef> pEffects;
            long effect_index = 0;
            GetParentThing().GetPBaseDef()->GetSubDef(&pEffects);
            if (!pEffects.IsNull()) {
                if (pEffects->GetEffectFromString("HEAL", effect_index)) {
                CThing* p_emitter_thing = CTCDParticleEmitter::Create(effect_index, GetParentThing().GetPos(), false);
                CTCDParticleEmitter* ptcd_emitter;
                if (IS_THING_ALIVE(p_emitter_thing) && p_emitter_thing->GetTCDriver(&ptcd_emitter))
                    ptcd_emitter->AttachToThing(GetParentThing(), 10, "", 0, 0.0f);
                }
            }
            if (!GetParentThing().HasTC(TCI_HEAL_LIFE)) {
                CTCHealLife* ptc_heal_life = static_cast<CTCHealLife*>(GetParentThing().AddTC("CTCHealLife", true, 0));
                ptc_heal_life->SetAICast(1);
            }
        }
    }
}
