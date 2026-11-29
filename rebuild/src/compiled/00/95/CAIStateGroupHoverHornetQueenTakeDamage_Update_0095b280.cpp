// CAIStateGroup_HoverHornetQueenTakeDamage::Update() -- advance the boss phase when ready; on a range attack hit within 90 frames of the last one, count it, and on the third register the target with the combat manager, mark the queen ready to attack and perform the dragon roar; terminate
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0095B280, length 352 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound @ 0x0040F020 (inlined GetInterface, 0xad = CTCBoss, bit 13 of +0x34),
//          CTCBoss::IsReadyForPhaseChange @ 0x007AEE90 / IncrementBossPhase @ 0x007AED20, CAIStateGroupBase::GetPWorld
//          @ 0x008FCFC0, CWorld::GetWorldFrame @ 0x0049D870, CThingCreatureBase::GetCombatManager @ 0x00661ED0 /
//          IsCombatant @ 0x00662410, CCombatManager::RegisterCombatant @ 0x006EDC50 / SetAttackerAsReadyToAttack
//          @ 0x006EA450, CBaseIntelligentPointer::GetPItem @ 0x00A01B50, CCreatureAction_DragonRoar ctor @ 0x0095CAC0
//          (creature, target; ret 8), CAIStateGroupBase::AIAction_CombatPerformActionAndWait @ 0x0097DA40,
//          ~CCombatActionBase @ 0x0062E900, CAIStateGroupBase::Terminate @ 0x008FCF40.
// Shape: the boss lookup is the out-parameter GetInterface (miss path reads the never-written slot, which shares the
//          key's home); the 0x114-byte action temporary fills the rest of the 0x118 frame.
// Layout: engine/CAIStateGroup_HoverHornetQueenTakeDamage.h (bIsRangeAttack +0x1d, RangeAttackCount +0x20,
//          FrameOfLastHit +0x24); PTarget (intelligent pointer) at +0x14 as in the landed IsRunnable 0x0095AA60.
#include "fable_compiler.h"
#define CAIStateGroup_HoverHornetQueenTakeDamage CAIStateGroup_HoverHornetQueenTakeDamageLayout
#include "engine/CAIStateGroup_HoverHornetQueenTakeDamage.h"
#undef CAIStateGroup_HoverHornetQueenTakeDamage

class CWorld;
class CAIStateGroupBase
{
public:
    void Terminate();   // 0x008FCF40
protected:
    CWorld& GetWorld() const;   // 0x008FCFC0 (Ego_r.pdb ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ)
};
class CAIStateGroup_EnemyCreatureBase : public CAIStateGroupBase
{
public:
};
class CAIStateGroup_HoverMovementBase : public CAIStateGroup_EnemyCreatureBase
{
public:
};
class CAIStateGroup_HoverHornetQueenTakeDamage : public CAIStateGroup_HoverMovementBase, public CAIStateGroup_HoverHornetQueenTakeDamageLayout
{
};

class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CCombatManager;
// Naming (NF481 gen): 0x00662410 ?IsInMeleeAsAttacker@CThingCreatureBase@@QBE_NXZ (was ?IsCombatant@CThing@@QAE_NXZ, MEMBER)
class CThingCreatureBase { public: bool IsInMeleeAsAttacker(void) const; };  // NF481: PDB declaration (bodiless, r3)
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    CCombatManager* GetCombatManager();         // 0x00661ED0
    bool IsCombatant();                         // 0x00662410
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};
class CThingCreatureBase;   // NF34: the PDB parameter type (no layout needed)
class CCombatManager { public:
    void RegisterCombatant(CThing* creature, CThing* target, bool flag);   // 0x006EDC50
    void SetAttackerAsReadyToAttack(const CThingCreatureBase& attacker, bool ready);   // 0x006EA450 (NF34: Ego_r + FableWin ?SetAttackerAsReadyToAttack@CCombatManager@@QAEXABVCThingCreatureBase@@_N@Z)
};
class CTCBoss { public:                                // interface 0xad
    bool IsReadyForPhaseChange() const;               // 0x007AEE90
    void IncrementBossPhase();                  // 0x007AED20
};
class CWorld { public:
    unsigned char _pad[0x4c];
    CCombatManager* PCombatManager;             // +0x4c
    static long __fastcall GetFrame();                // 0x0049D870 (static: the world pointer is evaluated and dropped)
};
class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* PCreature;                          // +0x18
};
class CCreatureActionBase { public:
    virtual ~CCreatureActionBase();             // vptr +0x00 (Ego_r.pdb ??1CCreatureActionBase@@UAE@XZ: virtual)
    unsigned char _body[0xa4];                  // +0x04..+0xa7
};
class CCombatActionBase : public CCreatureActionBase { public:
    unsigned char _combat[0x6c];                // +0xa8..+0x113
    virtual ~CCombatActionBase();               // 0x0062E900 (NF181 q4411: virtual, Ego_r.pdb / FableWin.pdb ??1CCombatActionBase@@UAE@XZ)
};
class CCreatureAction_DragonRoar : public CCombatActionBase { public:
    CCreatureAction_DragonRoar(CThing* creature, CThing* target);   // 0x0095CAC0
};

struct CAIStateGroupHoverHornetQueenTakeDamageMethods : CAIStateGroup_HoverHornetQueenTakeDamage {
    CAIBrain* Brain() const { return *(CAIBrain* const*)_pad_0x04; }
    CThing* GetCreature() const { return Brain()->PCreature; }
    CBaseIntelligentPointer& PTarget() { return *(CBaseIntelligentPointer*)_pad_0x14; }
    long AIAction_CombatPerformActionAndWait(CCreatureActionBase* action, bool wait);   // 0x0097DA40
    void Update();
};

void CAIStateGroupHoverHornetQueenTakeDamageMethods::Update()
{
    CTCBoss* boss;
    GetCreature()->GetInterface(&boss, 0xad);
    if (boss->IsReadyForPhaseChange())
        boss->IncrementBossPhase();
    if (bIsRangeAttack) {
        long elapsed = GetWorld().GetFrame() - FrameOfLastHit;
        FrameOfLastHit = GetWorld().GetFrame();
        if (elapsed < 90) {
            if (++RangeAttackCount >= 3) {
                CCombatManager* combat = GetCreature()->GetCombatManager();
                if (!reinterpret_cast<const CThingCreatureBase*>(GetCreature())->IsInMeleeAsAttacker()) {
                    CThing* creature = GetCreature();
                    combat->RegisterCombatant(creature, ((CThing*)PTarget().GetPItem()), true);
                }
                if (reinterpret_cast<const CThingCreatureBase*>(GetCreature())->IsInMeleeAsAttacker()) {
                    CThing* creature = GetCreature();
                    CWorld* world = &GetWorld();
                    world->PCombatManager->SetAttackerAsReadyToAttack(*(const CThingCreatureBase*)creature, true);
                }
                CThing* creature = GetCreature();
                AIAction_CombatPerformActionAndWait(&CCreatureAction_DragonRoar(creature, ((CThing*)PTarget().GetPItem())), false);
                Terminate();
                return;
            }
        } else {
            RangeAttackCount = 1;
        }
    }
    Terminate();
}