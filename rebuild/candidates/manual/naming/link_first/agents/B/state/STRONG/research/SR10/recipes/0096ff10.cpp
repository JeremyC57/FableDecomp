// CAIStateGroup_SummonerCharge::Update() -- with a live target: mark its stealth as in danger, start the charge-into action, schedule the next charge frame from the def's delay, then idle while the charge action runs until the target is in reach (or the action ends), then stop any running action and play the charge-strike (live target) or charge-out-of action; always terminates
// Leaf: ?Update@CAIStateGroup_SummonerCharge@@UAEXXZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Member accesses x/y/z respelled to the PDB X/Y/Z.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Naming wave 18: the global stand-in g_FramesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096FF10, 628 bytes, virtual, plain `ret`, esp frame 0x124.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50, IS_THING_ALIVE @ 0x004CC340 (__fastcall), CVectorMap::LowerBound
//          @ 0x0040F020 (inlined GetInterface 0x36 = CTCStealth), CTCStealth::SetAsInDanger @ 0x00747B80, CCombatActionBase
//          ctor @ 0x00857F30 / dtor @ 0x0062E900 (CCreatureAction_SummonerChargeInto, vtable 0x012971EC), CThingCreatureBase::
//          SetCurrentAction @ 0x006644F0 / IsPerformingAnyAction @ 0x006622A0 / FinishCurrentAction @ 0x00662650,
//          CAIStateGroupBase::GetPWorld @ 0x008FCFC0 / Terminate @ 0x008FCF40 / AIAction_DoNothing @ 0x0097E200 /
//          AIAction_CombatPerformActionAndWait @ 0x0097DA40, CWorld::GetWorldFrame @ 0x0049D870, CCurrentAction::GetActionCode
//          @ 0x00692620, CThing::GetPos @ 0x004C73D0, CCreatureAction_SummonerChargeOutOf ctors @ 0x00970420 /
//          0x00970370, CMainGameComponent::GetConstantFPS() @ 0x01375550.
// Layout: CAIStateGroupBase PBrain +0x04; CAIStateGroup_SummonerCharge PTarget +0x14, PDef +0x1c, NextFrameToCharge +0x20;
//          CAIBrain PCreature +0x18; CThing PBody +0x60 (Radius +0x34), interface bitset +0x20, map +0x44, flags +0x91;
//          CThingCreatureBase PCurrentAction +0x100 (Finished +0x61); CSummonerDef ChargeReach +0x44, ChargeDelay +0x48.
// Shape: the creature is read DIRECTLY as `PBrain->PCreature` at the loop head and in the reached block (parse-time field
//        chains take distinct scratch registers: PBrain ecx, creature eax, PBody edx), but through the inline GetCreature()
//        accessor at the SetCurrentAction call (the inline-expanded chain leaves eax for the action temp's lea).
class CBaseObject { };   // empty: the local CThing model below keeps its layout
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#include "engine/C3DVector.h"
class C2DVector { public:
    float x, y;
    C2DVector(float ax, float ay) : x(ax), y(ay) {}
    float GetLengthSquared() const { return x * x + y * y; }
};
struct CThingPhysicsBody {
    unsigned char _pad[0x34];
    float Radius;                               // +0x34
};
class CThing : public CBaseObject { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0xc];
    CThingPhysicsBody* PBody;                   // +0x60
    unsigned char _pad64[0x91 - 0x64];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    bool IsDead() const { return (m_flags91 & 1) != 0; }
    const C3DVector& GetPos() const;       // 0x004C73D0
    template<class T> FABLE_FORCEINLINE bool GetInterfaceX(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};
class CCreatureActionBase;
struct CCurrentAction {
    unsigned char _pad[0x61];
    unsigned char Finished;                     // +0x61
    long GetActionCode();                       // 0x00692620 (manifest "DrawGetEnvironment" label is propagated)
};
class CThingCreatureBase : public CThing { public:
    unsigned char _pad94[0x100 - 0x94];
    CCurrentAction* PCurrentAction;             // +0x100
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
    bool IsPerformingAnyAction() const;               // 0x006622A0
    // NF171 (2026-11-20, q11936): in-place respell of the row's existing local declaration: 0x00662650 is Ego_r.pdb 0x0053D510 + FableWin.pdb
    //   ?FinishCurrentAction@CThingCreatureBase@@QAEXXZ (engine/CThingCreatureBase.h FINISHACTION; the landed self row); was the made-up
    //   StopCurrentAction.
    void FinishCurrentAction();                 // 0x00662650
};
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_ITEM_NE
#include "engine/CIntelligentPointer.h"
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_IS_THING_ALIVE_NOINLINE
#include "rebuild_abi.h"
#include "engine/ThingAlive.h"
inline bool IsTargetAlive(const CIntelligentPointer<CThing>& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!(((CThing*)p.GetPItem())->m_flags91 & 1))
            return true;
    }
    return false;
}
class CTCStealth { public:                             // interface 0x36
    void SetAsInDanger(CThing* source, long status);   // 0x00747B80
};
class CSoundPair { public:
    long m_first;
    long m_second;
    CSoundPair() : m_first(0), m_second(0) { }
};
class CCreatureActionBase { public:
    virtual void v00();
    unsigned char _body[0xa4];
};
class CCombatActionBase : public CCreatureActionBase { public:
    unsigned char _combat[0x6c];
    CCombatActionBase(CThingCreatureBase* owner, CThing* thing, long actionCode, const CSoundPair& sound);   // 0x00857F30
    virtual ~CCombatActionBase();                       // 0x0062E900
};
struct CCreatureAction_SummonerChargeInto : CCombatActionBase {   // vtable 0x012971EC
    virtual void v00();
    CCreatureAction_SummonerChargeInto(CThingCreatureBase* owner, CThing* thing)
        : CCombatActionBase(owner, thing, 150, CSoundPair()) { }
};
struct CCreatureAction_SummonerChargeOutOf : CCombatActionBase {
    CCreatureAction_SummonerChargeOutOf(CThingCreatureBase* owner, CThing* thing);   // 0x00970420
    CCreatureAction_SummonerChargeOutOf(CThingCreatureBase* owner);   // 0x00970370
};
class CWorld { public:
    static long __fastcall GetFrame();                // 0x0049D870
};
class CMainGameComponent {
protected:
    static long ConstantFPS;                             // 0x01375550 ?ConstantFPS@CMainGameComponent@@1JA (protected static)
public:
    static long __fastcall GetConstantFPS() { return ConstantFPS; }   // Ego_r / FableWin ?GetConstantFPS@CMainGameComponent@@SIJXZ (inline)
};
class CSummonerDef { public:
    unsigned char _pad[0x44];
    float ChargeReach;                          // +0x44
    float ChargeDelay;                          // +0x48
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;              // +0x18
};
enum EAIActionReturn { };
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    long ScriptAIPriority;                      // +0x08
    void* Name_PStringData;                     // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;
    unsigned char Enabled;
    unsigned char _pad_0x13;
protected:
    CWorld& GetWorld() const;                        // 0x008FCFC0 ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (Ego_r/FableWin, protected; agentNF16: was GetPWorld)
public:
    void Terminate();                           protected: // 0x008FCF40
    EAIActionReturn AIAction_DoNothing(); public:                  // 0x0097E200
    long AIAction_CombatPerformActionAndWait(CCreatureActionBase* action, bool wait);   // 0x0097DA40
};
struct CAIStateGroup_SummonerCharge : CAIStateGroupBase {
    CIntelligentPointer<CThing> PTarget;           // +0x14
    const CSummonerDef* PDef;                   // +0x1c CDefPointer<const CSummonerDef>
    long NextFrameToCharge;                     // +0x20
    CThingCreatureBase* GetCreature() const { return PBrain->PCreature; }
    virtual void Update();
};

void CAIStateGroup_SummonerCharge::Update()
{
    if (!IsTargetAlive(PTarget)) {
        Terminate();
        return;
    }
    CTCStealth* stealth;
    if (((CThing*)PTarget.GetPItem())->GetInterfaceX(&stealth, 0x36))
        stealth->SetAsInDanger(GetCreature(), 3);
    CThingCreatureBase* owner = GetCreature();
    if (!GetCreature()->SetCurrentAction(CCreatureAction_SummonerChargeInto(owner, ((CThing*)PTarget.GetPItem())))) {
        Terminate();
        return;
    }
    CWorld* world = &GetWorld();
    long fps = CMainGameComponent::GetConstantFPS();
    const CSummonerDef* def = PDef;
    NextFrameToCharge = (long)((float)world->GetFrame() + (float)fps * def->ChargeDelay);
    bool reached = false;
    bool done = false;
    long actionCode = PBrain->PCreature->PCurrentAction->GetActionCode();
    do {
        float reach = PBrain->PCreature->PBody->Radius + PDef->ChargeReach;
        CCurrentAction* action = PBrain->PCreature->PCurrentAction;
        if (IsTargetAlive(PTarget)) {
            if (action == 0 || action->Finished) {
                reached = true;
                done = true;
            } else if (action->GetActionCode() != actionCode) {
                done = true;
            } else {
                CThingCreatureBase* creature = GetCreature();
                CThing* target = ((CThing*)PTarget.GetPItem());
                const C3DVector& from = creature->GetPos();
                const C3DVector& to = target->GetPos();
                float distanceSquared = C2DVector(to.X - from.X, to.Y - from.Y).GetLengthSquared();
                if (distanceSquared < reach * reach) {
                    reached = true;
                    done = true;
                }
            }
        } else {
            done = true;
        }
        if (AIAction_DoNothing() == 1) {
            Terminate();
            return;
        }
    } while (!done);
    if (reached) {
        if (PBrain->PCreature->IsPerformingAnyAction())
            PBrain->PCreature->FinishCurrentAction();
        if (IS_THING_ALIVE(PTarget)) {
            CThingCreatureBase* creature = GetCreature();
            AIAction_CombatPerformActionAndWait(&CCreatureAction_SummonerChargeOutOf(creature, ((CThing*)PTarget.GetPItem())), true);
        } else {
            AIAction_CombatPerformActionAndWait(&CCreatureAction_SummonerChargeOutOf(GetCreature()), true);
        }
    }
    Terminate();
}