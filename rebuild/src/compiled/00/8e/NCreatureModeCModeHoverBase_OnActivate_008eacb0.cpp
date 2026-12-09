// NCreatureMode::CModeHoverBase::OnActivate() -- activate the hover mode: the base OnActivate (a player also re-reads its movement speeds and finishes its current animation), build the hover-state table (three IDLE sectors, then the four directional SLOW / MEDIUM / FAST states of each speed whose FORWARD animation the creature has), pick the best state for a forward heading, start a random prefix animation unless the creature is acting, and create the hover particle effect attached to the effect helper point
// Leaf: ?OnActivate@CModeHoverBase@NCreatureMode@@UAEXXZ
// DEF65 hover5 (2026-12-09): the row-local CModeHoverBase, CAnimationEntry, CAnimInit, CAnimateThing, CTCAnimationComplex and CTCDParticleEmitter replaced by the shared
//   engine headers (NCreatureMode_CModeHoverBase.h with the add-only opt-in FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_CTORS; CAnimInit.h CTORS; CAnimateThing.h SETASFINISHED;
//   CTCDParticleEmitter.h FULL, whose Create takes its third argument explicitly). Same bytes.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008EACB0, 2548 bytes, thiscall `ret`, virtual: slot 5 of the CModeHoverBase vtable 0x01287D14
//   (also of CModeWalkInAllDirections 0x012687AC and CModeHoverNormal 0x012687FC, which inherit it).
// Identity: Ego_r.pdb ?OnActivate@CModeHoverBase@NCreatureMode@@UAEXXZ (donor 0x00911240, right after the ctor 0x009111A0 as retail
//   0x008EACB0 follows the ctor 0x008EAC40); FableWin.pdb 0x02AD16E0.
// Callees: CTCCreatureModeManager::CModeBase::OnActivate 0x0073AAC0 / GetWorld 0x0073A680, CThingPlayerCreature::InitialiseMovementSpeeds
//   0x006A9A00, CVectorMap LowerBound 0x0040F020 (inline GetTC TCI_ANIMATION), CTCAnimationComplex::GetAnimation 0x0070B460,
//   CAnimateThing::SetAsFinished 0x0070BE80 / SetMainAnim 0x0070D580, CAnimInit::Init 0x0070C050, operator+(const CCharString&, const char*)
//   0x0099F600, vector<CHoverState>::push_back 0x008EC1A0, NCreatureMode::GetAnimationFromCreature 0x008618B0, GetBestHoverState
//   0x008EA930, CModeHoverBase::InitialiseMovementSpeeds 0x008EA500, CThingCreatureBase::IsPerformingAnyAction 0x006622A0 /
//   GetRandomAnimFromName 0x00662D80, CDefClassBase::GetSubDef<CSpecialEffectsDef> 0x00669580, CSpecialEffectsDef::GetEffectFromString
//   0x00669D30, CThing::GetPos 0x004C73D0, CTCDParticleEmitter::Create 0x006E0880 / AttachToThing 0x006E0BE0, CBaseIntelligentPointer
//   0x00A01B10 / 0x00A01B50 / 0x00A01B90 / 0x00A01C10, CCharString copy 0x0099EC30 / = 0x0099EFB0 / dtor 0x0099EAE0.
// Virtuals: CModeHoverBase slots 12 GetAnimPrefix (+0x30), 13 GetAnimUpdateType (+0x34), 14 GetEffectName (+0x38), 15
//   GetEffectHelperPointName (+0x3c), all protected const (Ego_r / FableWin MBE).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CANIMINIT_CTORS
#define FABLE_RETAIL_CANIMATETHING_SETASFINISHED
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CMODEHOVERBASE_INITIALISEMOVEMENTSPEEDS
#define FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_PREDICATES
#define FABLE_RETAIL_CMODEHOVERBASE_HOVERSTATE_CTORS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ACTIONQUERY
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE_MOVEMENTSPEEDS
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CTCDriverBase.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefClassBase.h"
#include "engine/CSubDefClassBase.h"
#include "engine/CSpecialEffectsDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefinitionManager.h"

template<> __declspec(noinline) bool CDefClassBase::GetSubDef<CSpecialEffectsDef>(CDefPointer<const CSpecialEffectsDef>* out) const
{
    const CSubDefInfo* index;
    { CCharString name("CSpecialEffectsDef",-1); index=GetPSubDefInfo(name); }
    if(index) {
        CDefPointer<const CSpecialEffectsDef> result(PDefManager->GetPDefFromGlobalIndex(index->DefIndex));
        *out=result;
        return true;
    }
    return false;
}

CCharString __fastcall operator+(const CCharString& left, const char* right);          // 0x0099F600


#include "engine/CAnimationEntry.h"
#include "engine/CAnimInit.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/ETCInterfaceType.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"

namespace NCreatureMode {
const CAnimationEntry* __fastcall GetAnimationFromCreature(const CCharString& name, const CThingCreatureBase& creature);   // 0x008618B0

void CModeHoverBase::OnActivate()
{
    CTCCreatureModeManager::CModeBase::OnActivate();
    CThing& thing = ParentThing;
    if (thing.GetType() == 2) {
        ((CThingPlayerCreature&)thing).InitialiseMovementSpeeds();
        CTCAnimationComplex* animComplex;
        thing.GetTC(TCI_ANIMATION, &animComplex);
        animComplex->GetAnimation().SetAsFinished();
    }
    CThingCreatureBase& creature = (CThingCreatureBase&)ParentThing;
    CWorld& world = GetWorld();
    CCharString prefix = GetAnimPrefix();
    HoverStates.push_back(CHoverState(prefix + "IDLE", CRadialArea(0.0f / 360.0f, 121.0f / 360.0f), (EMovementType)0));
    HoverStates.push_back(CHoverState(prefix + "IDLE", CRadialArea(120.0f / 360.0f, 241.0f / 360.0f), (EMovementType)0));
    HoverStates.push_back(CHoverState(prefix + "IDLE", CRadialArea(240.0f / 360.0f, 1.0f / 360.0f), (EMovementType)0));
    if (GetAnimationFromCreature(prefix + "FORWARD_SLOW", creature) != 0) {
        HoverStates.push_back(CHoverState(prefix + "FORWARD_SLOW", CRadialArea(-45.0f / 360.0f, 46.0f / 360.0f), (EMovementType)8));
        HoverStates.push_back(CHoverState(prefix + "RIGHT_SLOW", CRadialArea(45.0f / 360.0f, 136.0f / 360.0f), (EMovementType)8));
        HoverStates.push_back(CHoverState(prefix + "BACK_SLOW", CRadialArea(135.0f / 360.0f, 226.0f / 360.0f), (EMovementType)8));
        HoverStates.push_back(CHoverState(prefix + "LEFT_SLOW", CRadialArea(225.0f / 360.0f, 316.0f / 360.0f), (EMovementType)8));
    }
    if (GetAnimationFromCreature(prefix + "FORWARD_MEDIUM", creature) != 0) {
        HoverStates.push_back(CHoverState(prefix + "FORWARD_MEDIUM", CRadialArea(-45.0f / 360.0f, 46.0f / 360.0f), (EMovementType)9));
        HoverStates.push_back(CHoverState(prefix + "RIGHT_MEDIUM", CRadialArea(45.0f / 360.0f, 136.0f / 360.0f), (EMovementType)9));
        HoverStates.push_back(CHoverState(prefix + "BACK_MEDIUM", CRadialArea(135.0f / 360.0f, 226.0f / 360.0f), (EMovementType)9));
        HoverStates.push_back(CHoverState(prefix + "LEFT_MEDIUM", CRadialArea(225.0f / 360.0f, 316.0f / 360.0f), (EMovementType)9));
    }
    if (GetAnimationFromCreature(prefix + "FORWARD_FAST", creature) != 0) {
        HoverStates.push_back(CHoverState(prefix + "FORWARD_FAST", CRadialArea(-45.0f / 360.0f, 46.0f / 360.0f), (EMovementType)10));
        HoverStates.push_back(CHoverState(prefix + "RIGHT_FAST", CRadialArea(45.0f / 360.0f, 136.0f / 360.0f), (EMovementType)10));
        HoverStates.push_back(CHoverState(prefix + "BACK_FAST", CRadialArea(135.0f / 360.0f, 226.0f / 360.0f), (EMovementType)10));
        HoverStates.push_back(CHoverState(prefix + "LEFT_FAST", CRadialArea(225.0f / 360.0f, 316.0f / 360.0f), (EMovementType)10));
    }
    CurrentMovementType = (EMovementType)0;
    PCurrentState = (CHoverState*)GetBestHoverState(C3DVector(0.0f, 0.0f, 0.0f), C3DVector(1.0f, 0.0f, 0.0f));
    CurrentName = PCurrentState->AnimName;
    InitialiseMovementSpeeds();
    if (!creature.IsPerformingAnyAction()) {
        CTCAnimationComplex* animComplex;
        ParentThing.GetTC(TCI_ANIMATION, &animComplex);
        CAnimateThing& animation = animComplex->GetAnimation();
        const CAnimationEntry& entry = creature.GetRandomAnimFromName(CurrentName, -1);
        animation.SetMainAnim(CAnimInit(5, 0, entry.BankIndex, GetAnimUpdateType(), true, 0, 100), 1, 0);
    }
    CDefPointer<const CSpecialEffectsDef> effects;
    if (creature.PeekBaseDef().GetSubDef(&effects)) {
        long effect = 0;
        if (effects->GetEffectFromString(GetEffectName(), effect)) {
            PParticleEffect = CIntelligentPointer<CThing>(CTCDParticleEmitter::Create(effect, creature.GetPos(), false));
            if (PParticleEffect.Get() && !PParticleEffect->IsDead()) {
                CTCDParticleEmitter* emitter = 0;
                PParticleEffect->PeekTCDriver(&emitter);
                emitter->AttachToThing(creature, 0xc, GetEffectHelperPointName(), 0, 0.0f);
            }
        }
    }
}
}