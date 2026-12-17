class CCombatAction;
// CCombatSequence_GenericRangedAttack::OnCreate() -- queue aim, fire and load projectile-weapon actions, then the base OnCreate
// Leaf: ?OnCreate@CCombatSequence_GenericRangedAttack@@UAEXXZ
// Naming (PLAN5 P4A_MIX16): the action pointer is CCountedPointer<CCombatActionBase>, as the 51 landed sibling OnCreate rows bind
//   0x00905FD0 (FableWin.pdb ?Reset@?$CCountedPointer@VCCombatActionBase@@@@QAEXPAVCCombatActionBase@@@Z; the CCreatureActionBase instance is
//   0x00668D90, a byte-identical body in the creature-action code).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00906050, 256 bytes (incl. int3 padding).
// Callees: operator new 0x00BFEA1A, CCreatureAction_GenericAimProjectileWeapon ctor 0x008BFB20,
//          CCreatureAction_GenericFireProjectileWeapon ctor 0x008BFA60,
//          CCreatureAction_GenericLoadProjectileWeapon ctor 0x008BFAC0, CCountedPointer::Reset 0x00905FD0,
//          CCombatSequenceBase::AddAction 0x008B0B10, base OnCreate 0x008B0650, operator delete 0x00BFE9BC.
// Shape: the landed one-action OnCreate family (0x00907BE0 TrollRockPursue) three times over one counted
// pointer local: it is default-constructed (both words zeroed, the stores scheduled past the first
// allocation's push), each `new X(owner, target)` (0x114-byte actions; ctors called with the sequence's
// owner +0x1c and target +0x20) is assigned through the out-of-line Reset and handed to AddAction; the
// destructor at the end is inlined (decrement the count block, destroy + delete it at zero).
// The engine header CCombatSequence_GenericRangedAttack.h is a flattened 0x2c-byte blob (no members), so
// the sequence is modelled locally like the landed relatives. Owner/target go through inline const
// getters GetCreature()/GetTarget(): direct member reads give a different eax/ecx/edx rotation for the
// AddAction address temporaries (eax,eax,eax instead of retail's eax,ecx,edx).
class CThingCreatureBase;
class CThing;

struct SCountBlock {
    long m_references;                      // +0
    void (__fastcall* m_pfnDestroy)(void*); // +4
    void* m_pObject;                        // +8
};

class CCombatActionBase { public:
    virtual void v00();
};

class CCreatureAction_GenericAimProjectileWeapon : public CCombatActionBase { public:
    unsigned char _body[0x110];             // sizeof = 0x114
    CCreatureAction_GenericAimProjectileWeapon(CThingCreatureBase& owner, CThingCreatureBase& target);   // 0x008BFB20 (Ego_r + FableWin AAV, 0)
};
class CCreatureAction_GenericFireProjectileWeapon : public CCombatActionBase { public:
    unsigned char _body[0x110];
    CCreatureAction_GenericFireProjectileWeapon(CThingCreatureBase& owner, CThingCreatureBase& target);   // 0x008BFA60 (Ego_r + FableWin AAV, 0)
};
class CCreatureAction_GenericLoadProjectileWeapon : public CCombatActionBase { public:
    unsigned char _body[0x110];
    CCreatureAction_GenericLoadProjectileWeapon(CThingCreatureBase& owner, CThingCreatureBase& target);   // 0x008BFAC0 (Ego_r + FableWin AAV, 0)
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
    CThingCreatureBase* m_pCreature;        // +0x1c owner
    CThing* m_pTarget;                      // +0x20 target
    CThingCreatureBase* GetCreature() const { return m_pCreature; }
    CThing* GetTarget() const { return m_pTarget; }
    // Naming (NF439 gen, 2026-11-25): callee 0x008B0B10 binds its PDB spelling ?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z (T1 target; was ?AddAction@CCombatSequenceBase@@QAEXABUCCountedPointer@@@Z).
    protected: void PushAction(CCombatAction& action); public:
    virtual void OnCreate();                // 0x008B0650
};

struct CCombatSequence_GenericRangedAttack : CCombatSequenceBase {
    virtual void OnCreate();
};

void CCombatSequence_GenericRangedAttack::OnCreate()
{
    CCountedPointer<CCombatActionBase> action;
    action = new CCreatureAction_GenericAimProjectileWeapon(*GetCreature(), *(CThingCreatureBase*)GetTarget());
    PushAction(*(CCombatAction*)&(action));
    action = new CCreatureAction_GenericFireProjectileWeapon(*GetCreature(), *(CThingCreatureBase*)GetTarget());
    PushAction(*(CCombatAction*)&(action));
    action = new CCreatureAction_GenericLoadProjectileWeapon(*GetCreature(), *(CThingCreatureBase*)GetTarget());
    PushAction(*(CCombatAction*)&(action));
    CCombatSequenceBase::OnCreate();
}