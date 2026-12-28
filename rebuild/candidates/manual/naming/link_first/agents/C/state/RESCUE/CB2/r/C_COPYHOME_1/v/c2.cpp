// CCreatureAction_BalverineCorneredJumpIntoSky::FinishAction() -- base FinishAction; make the balverine willable again, flying flag on, full alpha; when the jump ran its full time: put it down at EndPos facing a living target, enter an intangible mode (the battle def's time, else 5s) that ends in a lunge at the target (or a drop-in from the sky), and detach its attached particles
// Leaf: ?FinishAction@CCreatureAction_BalverineCorneredJumpIntoSky@@UAEXXZ
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x008E72D0 ??0CModeIntangible@NCreatureMode@@QAE@AAVCThing@@MPAVCCreatureActionBase@@@Z (was ??0CModeIntangible@@QAE@PAVCThing@@MPAVCCreatureActionBase@@@Z); the model class is wrapped in namespace NCreatureMode (PDB scope) with a using-declaration
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pCount->Info are the header CCountedPointer's (same offsets).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x008CCD70, 685 bytes (+ int3 padding), virtual FinishAction, plain `ret`.
// Callees: CCombatActionBase::FinishAction 0x00859A20 (direct), CBaseIntelligentPointer::GetPItem 0x00A01B50 (PCreature +8,
//   PTarget +0xa8), SetThingAsNotBloodyWillableAtAll 0x007E4040 (__fastcall, dl = false), the physics TC's slots 84 SetFlying
//   (+0x150), 31 SetPosition (+0x7c) and 75 SetRHSet (+0x12c), CTCGraphicAppearance::SetAlpha 0x004BFAC0, CThing::GetPos
//   0x004C73D0, C3DVector::AccurateNormalise @ 0x00A14440, CVectorMap::LowerBound 0x0040F020 (inlined GetInterface: 0x31
//   CTCCreatureModeManager bit 17 of +0x24, 0x82 attached particles bit 2 of +0x30), CDefClassBase::GetSubDef
//   <CBalverineBattleDef> 0x008CD0D0 ("CBalverineBattleDef" 0x01243B94; manifest "<CAICreatureWillPowerIndicatorDef>" is
//   propagated), operator new 0x00BFEA1A, CCreatureAction_BalverineLungeAttack(owner, target) 0x008CCC10 and
//   CCreatureAction_BalverineDropInFromSky(owner) 0x008CCBD0 (manifest "CCombatAction_GenericResponseToDrain/-Decapitation"
//   are propagated; their vtables 0x01283A54 / 0x0128390C), NCreatureMode::CModeIntangible(CThing*, float,
//   CCreatureActionBase*) 0x008E72D0, CCountedPointer<CModeBase>(CModeBase*) 0x00718A00, CTCCreatureModeManager::AddMode
//   0x0073ACC0, the particles' detach 0x007F8860 (manifest "Unwind@00fbdab0" is wrong). Constant 5.0f stored as an immediate.
// Layout: retail CCombatActionBase is 0x114 bytes (Ego_r.pdb 0x12c): PCreature +0x08, TotalTime +0x10, FramesRunning +0x1c,
//   PTarget +0xa8; EndPos (C3DVector*) +0x114 (PDB +0x12c), so `this` is modelled locally (the engine header carries PDB
//   offsets). CThing: interface bitset +0x20, map +0x44, PhysicsTC +0x60, GraphicAppearanceTC +0x64, def +0x70, dead bit
//   +0x91. CBalverineBattleDef's intangible time is the float at +0x44.
// Shape: the facing is `C3DVector(to.X - from.X, to.Y - from.Y, 0)` (Y first: ctor arguments right to left) normalised, then
//   copied into a CRightHandedSet temporary built with Up (0,0,1); the target thing is a named local fetched before the
//   creature's position. The def pointer is a zeroed CDefPointer released by its inline dtor; GetSubDef has a same-TU
//   out-only stand-in so VC7.1 keeps the def in ebp after the call (and the mode manager in its frame word). The lunge
//   action takes PCreature through an inline `operator CThingCreatureBase*()` -- the creature is fetched BEFORE the
//   target's GetPItem, which also gives retail's register map (direct GetPItem arguments put the mode manager in ebp).
// Naming wave 17: CTCGraphicAppearance is NGraphicAppearance::CTCGraphicAppearance (Ego_r ?SetAlpha@CTCGraphicAppearance@NGraphicAppearance@@QAEXE@Z; a class) -- the local model moved into the namespace (name-only).
// Naming (NF144, 2026-11-20; q6408): the local empty `struct CModeBase { };` and the local CTCCreatureModeManager replaced by the shared
//   engine/CTCCreatureModeManager.h (ADDMODEPOINTER, nested CModeBase); 0x0073ACC0 now binds the Ego_r.pdb
//   ?AddMode@CTCCreatureModeManager@@QAE_NV?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@@Z (was ...QAE_NV?$CCountedPointer@UCModeBase@@@@@Z) and
//   0x00718A00 the FableWin.pdb ??0?$CCountedPointer@VCModeBase@CTCCreatureModeManager@@@@QAE@PAVCModeBase@CTCCreatureModeManager@@@Z (was
//   ??0?$CCountedPointer@UCModeBase@@@@QAE@PAUCModeBase@@@Z). The header-less mode class keeps its token and its constructor spelling, now on
//   the shared CModeBase (the landed 0x0096DBC0 shape), its pad resized so sizeof stays the retail allocation.
// agentNF187 (q6321): the interface-0x82 stand-in struct CTCAttachedParticles replaced by CTCParticleAttacher (no shared header; the
//   shape of the landed 0x007DE710 / 0x00772BB0 on engine/CTCBase.h): DetachParticles 0x007F8860 now binds the Ego_r / FableWin spelling
//   ?DetachParticles@CTCParticleAttacher@@QAEXXZ (was ?DetachParticles@CTCAttachedParticles@@QAEXXZ).
#define FABLE_RETAIL_CDEFPOINTER_CDEFCLASSBASE_RELEASE_SIZE_BODY
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_ADDMODEPOINTER
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE
#define FABLE_RETAIL_CCREATUREACTIONBASE_FULL_MEMBERS
#define FABLE_RETAIL_MAZE_DEFENSIVE_MELEE_PASS27
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_COPYCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_FRAMEUPDATE
#define FABLE_RETAIL_CCOMBATACTIONBASE_INITIALISE
#define FABLE_RETAIL_CCOMBATACTIONBASE_FINISHACTION
#define FABLE_RETAIL_CCOMBATACTIONBASE_ONANIMATIONLOADED
#define FABLE_RETAIL_CCOMBATACTIONBASE_MELEE_OWN_VIRTUALS
#define FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR
#define FABLE_RETAIL_CCOMBATACTIONBASE_TARGETCTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEDRAGONBASE_MODEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_CTOR_INLINE
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_SETALPHA
#define FABLE_RETAIL_CCREATUREACTION_BALVERINECORNEREDJUMPINTOSKY_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEDROPINFROMSKY_VIRTUAL_MODEL
#define FABLE_RETAIL_CCREATUREACTION_BALVERINEDROPINFROMSKY_CTORS
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/CDefPointer.h"
#include "engine/CBalverineBattleDef.h"
#include "engine/CThingBaseDef.h"
#include "engine/CDefClassBase_GetSubDef.h"
#include "engine/CRightHandedSet.h"
#include "engine/ThingAlive.h"
#include "engine/CTCWillResponse.h"
#include "engine/CTCParticleAttacher.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"
#include "engine/NCreatureMode_CModeIntangible.h"
#include "engine/CCreatureAction_BalverineCorneredJumpIntoSky.h"
#include "engine/CCreatureAction_BalverineDropInFromSky.h"

void CCreatureAction_BalverineCorneredJumpIntoSky::FinishAction()
{
    CCombatActionBase::FinishAction();
    CTCWillResponse::SetThingAsNotBloodyWillableAtAll(PCreature.Get(), false);
    PCreature.Get()->GetPhysicsTC()->SetAsPushableByHero(true);
    PCreature.Get()->GetTCGraphicAppearance()->SetAlpha(0xff);
    if (TotalTime >= 0 && FramesRunning >= TotalTime) {
        if (IS_THING_ALIVE(PTarget)) {
            CTCPhysicsBase* physics = PCreature.Get()->GetPhysicsTC();
            physics->ResetPosition(*EndPos);
            CThing* target = PTarget.Get();
            const C3DVector& from = PCreature.Get()->GetPos();
            const C3DVector& to = target->GetPos();
            C3DVector forward(to.X - from.X, to.Y - from.Y, 0.0f);
            forward.AccurateNormalise();
            physics->SetRHSet(CRightHandedSet(C3DVector(0.0f, 0.0f, 1.0f), forward));
        }
        CTCCreatureModeManager* ptc_modes;
        if (PCreature.Get()->GetTC(TCI_ENTITY_MODE_MANAGER, &ptc_modes)) {
            CDefPointer<const CBalverineBattleDef> def;
            float time = 5.0f;
            if (PCreature.Get()->PeekBaseDef().GetSubDef(&def))
                time = def->TimeInTrees;
            CCreatureActionBase* next;
            if (IS_THING_ALIVE(PTarget))
                next = new CCreatureAction_BalverineDropInFromSky(*PCreature.Get(), *PTarget.Get());
            else
                next = new CCreatureAction_BalverineDropInFromSky(*PCreature.Get());
            ptc_modes->AddMode(CCountedPointer<CTCCreatureModeManager::CModeBase>(new NCreatureMode::CModeIntangible(*PCreature.Get(), time, next)));
        }
        CTCParticleAttacher* ptc_particles;
        if (PCreature.Get()->GetTC(TCI_PARTICLE_ATTACHER, &ptc_particles))
            ptc_particles->DetachParticles();
    }
}
