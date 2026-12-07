// CCreatureAction_WaspQueenDeath::FinishAction() -- detach the live emitter's particle-emitter driver, base FinishAction, then restart the death loop with a fresh CCreatureAction_WaspQueenDie(owner, 0).
// Leaf: ?FinishAction@CCreatureAction_WaspQueenDeath@@UAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008C52C0, length 165 bytes (+ int3 padding), plain `ret` (virtual, slot 4).
// Port (agent BEH36 uOB, 2026-12-07): the row-local CThing / CTCDParticleEmitter / CIntelligentPointer / CCombatActionBase models replaced by the
// shared headers (the 0x00858CC0 preamble of this run plus CTCDParticleEmitter.h FULL); self ?FinishAction@CCreatureAction_WaspQueenDeath@@UAEXXZ
// (Ego_r + FableWin; was the stand-in QAE). Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50; ?Detach@CTCDParticleEmitter@@QAEXXZ 0x006E0DE0
// (Ego_r 0x005354A0 + FableWin 0x01D682A0, right after AttachToCamera = retail 0x006E0DB0; `jmp ClearAttachments`; was the stand-in
// ClearAttachments_006e0de0), reached through the inline CThing::PeekTCDriver (bit 75 = TCI_PARTICLE_EMITTER at +0x28, PTCDriver +0x5C);
// ?FinishAction@CCombatActionBase@@MAEXXZ 0x00859A20; the inline ??0CCreatureAction_WaspQueenDie@@QAE@AAVCThingCreatureBase@@J@Z (FableWin, one
// PDB set; base ??0CCombatActionBase@@QAE@AAVCThingCreatureBase@@JABVCSoundPair@@@Z 0x00858030 with 250 and CSoundPair(), vftable 0x01280D84,
// LoopNum); ?SetCurrentAction@CThingCreatureBase@@QAE_NABVCCreatureActionBase@@@Z 0x006644F0; ~CCombatActionBase 0x0062E900.
// Classes without a shared header (as the landed 0x008C5370): CCreatureAction_WaspQueenDie (Ego_r LoopNum +0x12C, retail +0x114) and
// CCreatureAction_WaspQueenDeath (Ego_r PEmitter CIntelligentPointer<CThing> +0x12C, retail +0x114); the virtual overrides each class
// declares are its U.. spellings (Ego_r + FableWin; HasFrameUpdate FableWin only: one PDB set).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_HASTC_FORCEINLINE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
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
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_KRAKEN_ROAR
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/ThingAlive.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CTCDParticleEmitter.h"
#include "engine/CCreatureActionBase.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
#include "engine/CTCPhysicsBase.h"

class CCreatureAction_WaspQueenDie : public CCombatActionBase {        // retail sizeof 0x118, vtable 0x01280D84 (no shared header)
public:
    CCreatureAction_WaspQueenDie(CThingCreatureBase& creature, long loop_num)   // FableWin.pdb inline ctor
        : CCombatActionBase(creature, 250, CSoundPair())
        , LoopNum(loop_num)
    {
    }
    virtual void FrameUpdate();                                          // 0x008C3F20
    virtual void Initialise();                                           // 0x008C3E50
    virtual CCreatureActionBase* Clone() const;                          // 0x008C5E90
    virtual bool HasFrameUpdate() const;                                 // 0x008C5B70
    virtual void FinishAction();                                         // 0x008C5370
protected:
    long LoopNum;                                                        // +0x114 (Ego_r.pdb +0x12c)
};

class CCreatureAction_WaspQueenDeath : public CCombatActionBase {      // retail sizeof 0x11C (no shared header)
public:
    virtual void Initialise();                                           // 0x008C4CB0
    virtual CCreatureActionBase* Clone() const;                          // 0x006F8530
    virtual void FinishAction();
protected:
    CIntelligentPointer<CThing> PEmitter;                                // +0x114 (Ego_r.pdb +0x12c)
};

void CCreatureAction_WaspQueenDeath::FinishAction()
{
    CTCDParticleEmitter* pemitter;
    if (IS_THING_ALIVE(PEmitter) && PEmitter->PeekTCDriver(&pemitter))
        pemitter->Detach();
    CCombatActionBase::FinishAction();
    PCreature->SetCurrentAction(CCreatureAction_WaspQueenDie(*PCreature.Get(), 0));
}
