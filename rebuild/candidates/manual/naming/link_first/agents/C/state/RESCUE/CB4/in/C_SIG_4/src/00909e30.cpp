class CCombatAction;
// CCombatSequenceWhisperAttackBigCombo::OnCreate() -- queue Whisper's big combo: four CCreatureAction_InterruptableMidAttack(owner, target) actions (code 150, no sounds) through AddAction, then the base OnCreate; the counted-pointer temporary is released inline
// Leaf: ?OnCreate@CCombatSequenceWhisperAttackBigCombo@@UAEXXZ
// Naming (PLAN5 P4A_MIX16): the action pointer is CCountedPointer<CCombatActionBase>, as the 51 landed sibling OnCreate rows bind
//   0x00905FD0 (FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z; the CCreatureActionBase instance is
//   0x00668D90, a byte-identical body in the creature-action code).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00909E30, 405 bytes (416 with padding).
// Callees: operator new 0x00BFEA1A (0x118 bytes), CCombatActionBase(CThingCreatureBase*, CThing*, long, const
//          CSoundPair&) 0x00857F30 (CCreatureAction_InterruptableMidAttack vtable 0x01262EDC, RTTI), the counted
//          pointer's Reset 0x00905FD0, CCombatSequenceBase::AddAction 0x008B0B10 (label std::vector::push_back is
//          propagated), CCombatSequenceBase::OnCreate 0x008B0650, operator delete 0x00BFE9BC.
//
// Shape: the landed CCombatSequence OnCreate family (0x009067B0): one default-constructed counted pointer
// assigned four times through Reset, the action's inline ctor passing a zeroed CSoundPair temporary; the
// zero register (ebx) is hoisted over all four allocations.
// Model: the landed sibling CCombatSequenceJacksCombo::OnCreate (0x0090A1F0) with a fourth action.
// Layout: local model (engine/CCombatSequenceWhisperAttackBigCombo.h is a flattened base blob); CCombatSequenceBase
// owner +0x1c / target +0x20 as the landed family.
class CThingCreatureBase;
class CThing;

struct SCountBlock {
    long m_references;                      // +0
    void (__fastcall* m_pfnDestroy)(void*); // +4
    void* m_pObject;                        // +8
};

class CSoundPair { public:                         // the zeroed two-dword sound argument of CCombatActionBase
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};

class CCombatActionBase { public:
    virtual void v00();
    CCombatActionBase() { }
    CCombatActionBase(CThingCreatureBase& owner, CThing& thing, long actionCode, const CSoundPair& sound);   // 0x00857F30
};

template <class T> struct CCountedPointer {
    CCombatActionBase* m_pObject;           // +0
    SCountBlock* m_pCount;                  // +4
    CCountedPointer() : m_pObject(0), m_pCount(0) { }
    CCountedPointer& operator=(CCombatActionBase* object) { Reset(object); return *this; }
    void Reset(CCombatActionBase* object);  // 0x00905FD0
    ~CCountedPointer()
    {
        if (m_pCount) {
            --m_pCount->m_references;
            if (m_pCount->m_references == 0) {
                m_pCount->m_pfnDestroy(m_pCount->m_pObject);
                delete m_pCount;
            }
        }
        m_pObject = 0;
        m_pCount = 0;
    }
};

class CCombatSequenceBase { public:
    virtual void v00();
    unsigned char _pad[0x18];
    CThingCreatureBase* m_pOwner;           // +0x1c
    CThing* m_pTarget;                      // +0x20
    // Naming (NF439 gen, 2026-11-25): callee 0x008B0B10 binds its PDB spelling ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z (T1 target; was ?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z).
    protected: void PushAction(CCombatAction& action); public:
    virtual void OnCreate();                // 0x008B0650
};

class CCreatureAction_InterruptableMidAttack : public CCombatActionBase { public:   // vtable 0x01262EDC
    unsigned char _body[0x114];             // sizeof = 0x118
    virtual void v00();
    CCreatureAction_InterruptableMidAttack(CThingCreatureBase* owner, CThing* thing)
        : CCombatActionBase(*owner, *thing, 150, CSoundPair()) { }
};

struct CCombatSequenceWhisperAttackBigCombo : CCombatSequenceBase {
    virtual void OnCreate();
};

void CCombatSequenceWhisperAttackBigCombo::OnCreate()
{
    CCountedPointer<CCombatActionBase> action;
    action = new CCreatureAction_InterruptableMidAttack(m_pOwner, m_pTarget);
    PushAction(*(CCombatAction*)&(action));
    action = new CCreatureAction_InterruptableMidAttack(m_pOwner, m_pTarget);
    PushAction(*(CCombatAction*)&(action));
    action = new CCreatureAction_InterruptableMidAttack(m_pOwner, m_pTarget);
    PushAction(*(CCombatAction*)&(action));
    action = new CCreatureAction_InterruptableMidAttack(m_pOwner, m_pTarget);
    PushAction(*(CCombatAction*)&(action));
    CCombatSequenceBase::OnCreate();
}