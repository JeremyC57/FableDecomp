// NCreatureMode::CModeDazed::Recover() -- the dazed creature recovers: set it performing the "recover from dazed" combat action
// Leaf: ?Recover@CModeDazed@NCreatureMode@@EAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x008DE620, 45 bytes (+ int3 padding), `ret`; vtable 0x01267CC4 slot 15.
// Callees: CCombatAction_RecoverFromDazed::CCombatAction_RecoverFromDazed(CThingCreatureBase*) @ 0x008E43A0 (landed; the
//   manifest label "CCreatureAction_BattleChargeTurnLeft" is propagated: the ctor stores vtable 0x01285C94 =
//   CCombatAction_RecoverFromDazed and the "DAZED_RECOVER" animation), CThingCreatureBase::SetCurrentAction @ 0x006644F0,
//   ~CCombatActionBase @ 0x0062E900 (the action declares no dtor; retail sizeof 0x114 = the frame).
// Name: FableWin.pdb `?Recover@CModeDazed@NCreatureMode@@EAEXXZ` (private virtual, slot 15 of the out-of-action modes).
// Shape: as the landed CModeScorpionKingExhausted::Recover @ 0x008DF640: an explicit action temporary passed by reference
//   (the ctor's returned `this` is pushed); the creature is a named local in esi for the ctor argument and the call.
// Naming (NF459, r454b unit with 0x008E43A0): the CCombatAction_RecoverFromDazed constructor takes `CThingCreatureBase&` (PDB spelling ??0CCombatAction_RecoverFromDazed@@QAE@AAVCThingCreatureBase@@@Z); the construction passes `*p` for `p`, the same pointer, so the object is unchanged but for the callee name.
class CCreatureActionBase;

class CThingCreatureBase { public:
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
};

class CCreatureActionBase { public:               // retail sizeof 0xa8
    virtual void v00();
    unsigned char _body[0xa4];
};
class CCombatActionBase : public CCreatureActionBase { public:   // retail sizeof 0x114
    unsigned char _combat[0x6c];
    virtual ~CCombatActionBase();                  // 0x0062E900
};
class CCombatAction_RecoverFromDazed : public CCombatActionBase { public:
    CCombatAction_RecoverFromDazed(CThingCreatureBase& owner);   // 0x008E43A0
};

struct CModeBase {                         // CTCCreatureModeManager::CModeBase, retail 0x1c
    virtual void v00();
    CThingCreatureBase* ParentThing;       // +0x04
    unsigned char       _body[0x14];
};

namespace NCreatureMode {
struct CModeDazed : CModeBase {            // vtable 0x01267CC4 (CModeOutOfActionBase family)
    private:
    virtual void Recover();
    public:
};
}

void NCreatureMode::CModeDazed::Recover()
{
    CThingCreatureBase* creature = ParentThing;
    creature->SetCurrentAction(CCombatAction_RecoverFromDazed(*creature));
}