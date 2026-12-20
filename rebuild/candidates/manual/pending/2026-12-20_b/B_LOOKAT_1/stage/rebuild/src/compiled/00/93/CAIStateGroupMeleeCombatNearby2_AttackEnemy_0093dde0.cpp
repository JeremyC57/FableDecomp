// Leaf: ?AttackEnemy@CAIStateGroup_MeleeCombatNearby2@@AAEXXZ
// CAIStateGroup_MeleeCombatNearby2::AttackEnemy() -- mark the creature ready to attack, then while not stopping (and still runnable, a combatant and within ring range of the target) post a pump-combat-actions brain output looking at the enemy and yield; terminate if the group starts stopping
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093DDE0, length 479 bytes (+ int3 padding).
// Callees: CThingCreatureBase::IsInMeleeAsAttacker @ 0x00662410 (three times), the brain world accessor @ 0x008FCFC0
// (combat manager +0x4c), CCombatManager::SetAttackerAsReadyToAttack @ 0x006EA450, CCombatManager::IsCreatureInAttackRingSector @
// 0x006E94D0, CAIStateGroupBase::IsStopping @ 0x008FD010, own virtual slot 14 IsStillRunnable(bool), CBaseIntelligentPointer
// ctor @ 0x00A01B10 / GetPItem @ 0x00A01B50 / SetPItem @ 0x00A01B90 / dtor @ 0x00A01C10, operator delete @ 0x00BFE9BC (the
// action count block), CAIBrain::SetOutput @ 0x0088B8F0, the brain's virtual slot 2 (SuspendSuspendableProcess), Terminate @ 0x008FCF40,
// ~CBrainOutput @ 0x006D60C0 (out of line on the stopping exit only).
// Shape: the CBrainOutput constructor and CBrainOutput::SetAsLookAtThing (0x0093E760, this TU) are inline; the output's
// destructor is inlined at the loop's block end and called out of line on the early return (the inline-once band); the
// CIntelligentPointer<const CThing> vtable 0x01237F1C and zero live in ebp/ebx across the loop; the 8-byte look-at
// temporary inside the loop gives the `and esp,-8` frame.
// Layout: CBrainOutput from Ego_r.pdb (landed 0x00835620 / 0x006D60C0 models); the state group is local (the engine
// header flattens the base), PEnemy +0x14.
// Name fix (agentNF26, 2026-11-12): CThingCreatureBase::IsInMeleeAsAttacker 0x00662410 is ?IsInMeleeAsAttacker@CThingCreatureBase@@QBE_NXZ
//   (Ego_r.pdb + FableWin.pdb; body GetCombatManager().IsAttacker(*this)); was IsRegisteredCombatant (in neither PDB).
// Name fix (B2 kit B_LOOKAT_1, 2026-12-20): the local CBrainOutput::SetAsLookAtThing takes `const CThing&`, the PDB spelling
//   ?SetAsLookAtThing@CBrainOutput@@QAEXABVCThing@@J@Z (FableWin.pdb + Ego_r.pdb) its home 0x0093E760 now defines; was the pointer stand-in.
//   Its local intelligent pointer is the template CIntelligentPointer<const CThing> (the vtable spelling the table binds at 0x01237F1C), so the
//   pick-any copy equals the home's; no placeholder v00 slots, so the virtual destructor is vftable slot 0 as in retail.
#include "fable_compiler.h"
class CThing;

class CBaseObject;
struct CBaseIntelligentPointer {                // 8 bytes: vptr + the pointee link
    CThing* m_pItem;                            // +0x04
    CBaseIntelligentPointer();                  // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                 // 0x00A01C10
    void SetPItem(CBaseObject*a0);          // 0x00A01B90
    CBaseObject* GetPItem() const;                   // 0x00A01B50
};
template<class T> struct CIntelligentPointer : CBaseIntelligentPointer {   // CIntelligentPointer<const CThing>, vtable 0x01237F1C
    CIntelligentPointer() : CBaseIntelligentPointer() { }
};

class CCreatureActionBase;
struct SCountBlock {                            // the shared count block of a CCountedPointer
    long m_references;                          // +0x00
    void (__fastcall* m_pfnDestroy)(CCreatureActionBase*);   // +0x04
    CCreatureActionBase* m_pObject;             // +0x08
};
struct CCountedPointer_CCreatureActionBase {    // {object, count block}
    CCreatureActionBase* m_pObject;             // +0x00
    SCountBlock*         m_pCount;              // +0x04
    CCountedPointer_CCreatureActionBase() : m_pObject(0), m_pCount(0) { }
    FABLE_FORCEINLINE ~CCountedPointer_CCreatureActionBase()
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
    FABLE_FORCEINLINE void Reset(CCreatureActionBase* object)
    {
        if (m_pCount) {
            --m_pCount->m_references;
            if (m_pCount->m_references == 0) {
                m_pCount->m_pfnDestroy(m_pCount->m_pObject);
                delete m_pCount;
            }
        }
        m_pCount = 0;
        m_pObject = object;
    }
};
#include "engine/C3DVector.h"
class CNavigationInput { public:                       // 24 bytes (Ego_r.pdb): Destination is left to the caller
    C3DVector Destination;                      // +0x00
    float Proximity;                            // +0x0c (float zero stores are immediates, the long uses the zero register)
    long MovementType;                          // +0x10 EMovementType
    float Speed;                                // +0x14
    CNavigationInput() : Proximity(0.0f), MovementType(0), Speed(0.0f) { }
};
class CBrainOutput { public:
    unsigned long                       Types;            // +0x00
    long                                LookFlags;        // +0x04
    CNavigationInput                    NavigationInput;  // +0x08
    CCountedPointer_CCreatureActionBase PAction;          // +0x20
    C3DVector                           MoveToPos;        // +0x28
    C3DVector                           LookAtPos;        // +0x34
    CIntelligentPointer<const CThing>   LookAtThing;      // +0x40
    CBrainOutput()
        : NavigationInput(), PAction(), LookAtThing()
    {
        Types = 0;
        LookFlags = 0;
        PAction.Reset(0);
    }
    ~CBrainOutput();                            // 0x006D60C0 (body below, this TU)
    void SetAsLookAtThing(const CThing& thing, long lookFlags)
    {
        Types |= 4;
        {
            CIntelligentPointer<const CThing> pointer;
            pointer.SetPItem((CBaseObject*)&thing);
            LookAtThing.SetPItem((CBaseObject*)(((CThing*)pointer.GetPItem())));
        }
        LookFlags = lookFlags;
    }
};
inline CBrainOutput::~CBrainOutput()
{
}

class CThingCreatureBase { public:
    bool IsInMeleeAsAttacker() const;         // 0x00662410
};

class CCombatManager { public:
    void SetAttackerAsReadyToAttack(const CThingCreatureBase& attacker, bool ready);   // 0x006EA450 (NF34: Ego_r + FableWin ?SetAttackerAsReadyToAttack@CCombatManager@@QAEXABVCThingCreatureBase@@_N@Z)
    bool IsCreatureInAttackRingSector(const CThingCreatureBase& creature) const;   // 0x006E94D0 (Ego_r/FableWin ?IsCreatureInAttackRingSector@CCombatManager@@QBE_NABVCThingCreatureBase@@@Z)
};
class CWorld { public:
    unsigned char _pad0[0x4c];
    CCombatManager* CombatManager;              // +0x4c
    CCombatManager* GetPCombatManager() const { return CombatManager; }
};

class CAIBrain { public:
    virtual void v00(); virtual void v01();
    virtual bool SuspendSuspendableProcess();                       // slot 2 (+0x08) 0x00A44840 ?SuspendSuspendableProcess@CSuspendableProcessMicrothread@@UAE_NXZ (Ego_r.pdb + FableWin.pdb, inherited; was the stand-in Yield; name-fix 2026-11-12)
    unsigned char _pad04[0x14];
    CThingCreatureBase* PCreature;              // +0x18
    void SetOutput(const CBrainOutput& output);  // 0x0088B8F0 ?SetOutput@CAIBrain@@QAEXABVCBrainOutput@@@Z (Ego_r.pdb + FableWin.pdb; was the stand-in SetOutput; name-fix 2026-11-12)
};

class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();               // slot 0
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13();
    virtual bool IsStillRunnable(bool checkEnemy);  // slot 14 (+0x38)
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
protected:
    CWorld& GetWorld() const;                        // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
protected:
    bool IsStopping() const;                          // 0x008FD010 (Ego_r.pdb protected const)
public:
    void Terminate();                           // 0x008FCF40
};

struct CAIStateGroup_MeleeCombatNearby2 : CAIStateGroupBase {
    CBaseIntelligentPointer PEnemy;             // +0x14
    private:
    void AttackEnemy();
    public:
};

void CAIStateGroup_MeleeCombatNearby2::AttackEnemy()
{
    if (PBrain->PCreature->IsInMeleeAsAttacker()) {
        CThingCreatureBase* creature = PBrain->PCreature;
        CWorld* world = &GetWorld();
        world->CombatManager->SetAttackerAsReadyToAttack(*creature, true);
    }
    while (!IsStopping()) {
        if (!IsStillRunnable(true))
            return;
        if (!PBrain->PCreature->IsInMeleeAsAttacker())
            return;
        if (!PBrain->PCreature->IsInMeleeAsAttacker())
            return;
        CThingCreatureBase* creature = PBrain->PCreature;
        CWorld* world = &GetWorld();
        if (!world->GetPCombatManager()->IsCreatureInAttackRingSector(*creature))
            return;
        CBrainOutput output;
        output.Types |= 0x20;
        output.SetAsLookAtThing(*((CThing*)PEnemy.GetPItem()), 0x11);
        PBrain->SetOutput(output);
        PBrain->SuspendSuspendableProcess();
        if (IsStopping()) {
            Terminate();
            return;
        }
    }
}