// Leaf: ?MoveToEnemyCreatureCombatPosition@CAIStateGroup_MeleeCombatNearby2@@AAE_NXZ
// CAIStateGroup_MeleeCombatNearby2::MoveToEnemyCreatureCombatPosition() -- keep moving (to within 0.5) towards the combat manager's preferred position for the creature, refreshing it every fifth frame (UID-staggered) or after 6 frames; tells the manager when the position proves unreachable; false when the creature stops being a combatant or a move fails, true once in position or no longer runnable
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0093E090, length 428 bytes (+ int3 padding).
// Callees: the brain world accessor @ 0x008FCFC0 (combat manager +0x4c, three times), CCombatManager::GetPreferredPos @ 0x006EA770
// (C3DVector by hidden pointer), CWorld::GetWorldFrame (static) @ 0x0049D870, own virtual slot 14 IsStillRunnable(bool),
// IsEnemyCreatureInCombatPosition @ 0x0093DCD0, CThingCreatureBase::IsInMeleeAsAttacker @ 0x00662410 (twice), __aullrem
// @ 0x00BFEBB0, CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (PEnemy +0x14), AIAction_MoveToPosProximity @ 0x0097E890,
// CCombatManager @ 0x006E9D10 (autoname label only), CVectorMap::LowerBound inlined (navigation interface 7, result unused).
// Shape: the UID is read through a named creature local before the static frame call (edi:ebx), the last frame lives in
// ebp; the inline navigation lookup has no consumer, so only its binary-search loop survives.
// Layout: engine/CAIStateGroup_MeleeCombatNearby2.h flattens the base; local model with its PEnemy (+0x14); CThing UID +0x18.
// Name fix (agentNF6 2026-11-10): CCombatManager::GetPreferredPos 0x006EA770 is ?GetPreferredPos@CCombatManager@@QBE?AVC3DVector@@ABVCThingCreatureBase@@@Z (Ego_r.pdb / FableWin.pdb): const, creature by reference.
// Name fix (agentNF26, 2026-11-12): CThingCreatureBase::IsInMeleeAsAttacker 0x00662410 is ?IsInMeleeAsAttacker@CThingCreatureBase@@QBE_NXZ
//   (Ego_r.pdb + FableWin.pdb; body GetCombatManager().IsAttacker(*this)); was IsRegisteredCombatant (in neither PDB).
#include "fable_compiler.h"
class CTCBase;

#include "engine/C3DVector.h"

struct CInterfaceMap {
    struct SEntry { long type; CTCBase* component; };
    SEntry* first;
    SEntry* last;
    SEntry* LowerBound(const long* type)
    {
        SEntry* it = first;
        long count = last - first;
        while (count > 0) {
            long half = count / 2;
            SEntry* middle = it + half;
            if (middle->type < *type) {
                it = middle + 1;
                count = count - half - 1;
            } else
                count = half;
        }
        return it;
    }
};

struct CPhysicsBody {
    unsigned char _pad[0x34];
    float m_radius;                             // +0x34
    float GetDiameter() const { return m_radius * 2.0f; }
};

class CThing { public:
    unsigned char _pad0[0x18];
    unsigned __int64 UID;                       // +0x18
    unsigned long m_presentBits[9];             // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad4c[0x14];
    CPhysicsBody* m_pBody;                      // +0x60
    unsigned char _pad64[0x2d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    unsigned char HasTC(long interfaceType) const { return (unsigned char)((m_presentBits[interfaceType >> 5] >> (interfaceType & 31)) & 1); }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        const unsigned char& present = HasTC(interfaceType);
        if (present) {
            long type = interfaceType;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::SEntry* it = map->LowerBound(&type);
            *ppOut = (T*)((it == map->last || interfaceType < it->type) ? map->last : it)->component;
        }
        return present != 0;
    }
};

class CThingCreatureBase : public CThing { public:
    bool IsInMeleeAsAttacker() const;         // 0x00662410
};

class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;                            // +0x04
    CBaseIntelligentPointer();                  // 0x00A01B10
    CBaseObject* GetPItem() const;                   // 0x00A01B50
    void SetPItem(CThing* item);                // 0x00A01B90
};
struct CIntelligentPointerCreature : CBaseIntelligentPointer {
    virtual void v00();
};
struct CIntelligentPointerConstThing : CBaseIntelligentPointer {     // CIntelligentPointer<const CThing>, vtable 0x01237F1C
    virtual void v00();
    CIntelligentPointerConstThing(const CIntelligentPointerCreature& other) : CBaseIntelligentPointer() { SetPItem(((CThing*)other.GetPItem())); }
};

class CTCCreatureNavigation { public:                  // interface 7
    bool IsPosNavLineOfSightTo(const C3DVector& pos);      // 0x006CBA20
};

class CCombatManager { public:
    C3DVector GetPreferredPos(const CThingCreatureBase& creature) const;        // 0x006EA770
    bool IsCreatureOnRotatingCombatRing(CThingCreatureBase* creature);  // 0x006E9700
    void SetAttackerProngAsInvalid(CThingCreatureBase& attacker);       // 0x006E9D10 (NF306: Ego_r + FableWin QAE, reference; was OnCombatPositionUnreachable(CThingCreatureBase*); called when the move returns 3)
};
class CWorld { public:
    unsigned char _pad0[0x4c];
    CCombatManager* CombatManager;              // +0x4c
    CCombatManager* GetPCombatManager() const { return CombatManager; }
    static long __fastcall GetFrame();     // 0x0049D870
};

class CAIBrain { public:
    unsigned char _pad[0x18];
    CThingCreatureBase* PCreature;              // +0x18
};

// NF51 (round 7): the AI state-group base comes from the shared engine/CAIStateGroupBase.h (was a local CAIStateGroupBase model
// with long / bool* / CThing* parameters): the callee 0x0097E890 is the protected
// ?AIAction_MoveToPosProximity@CAIStateGroupBase@@IAE?AW4EAIActionReturn@@W4EAIActionRepeat@@VC3DVector@@MAA_NW4EMovementType@@_N44PBVCThing@@4M@Z
// (Ego_r.pdb / FableWin.pdb; header _MEMBERS + _AIACTIONS + _MOVETOPOSPROXIMITY) with the Ego_r enums of engine/fable_ai_action_enums.h;
// GetWorld 0x008FCFC0 is the header's protected ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ (_GOTOBED_WORLD); the local slot list
// leaves only IsStillRunnable (slot 14), now declared on the derived class.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_MOVETOPOSPROXIMITY
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#include "engine/fable_ai_action_enums.h"
#include "engine/CAIStateGroupBase.h"

struct CAIStateGroup_MeleeCombatNearby2 : CAIStateGroupBase {
    virtual bool IsStillRunnable(bool checkEnemy);  // slot 14 (+0x38), first after the base's 14 slots (0..13)
    CIntelligentPointerCreature PEnemy;         // +0x14
    private: bool IsEnemyCreatureInCombatPosition() const; public:     // 0x0093DCD0
    private:
    bool MoveToEnemyCreatureCombatPosition();
    public:
};

bool CAIStateGroup_MeleeCombatNearby2::MoveToEnemyCreatureCombatPosition()
{
    bool arrived = false;
    CThingCreatureBase* creature = PBrain->PCreature;
    CWorld* world = &GetWorld();
    C3DVector pos = world->GetPCombatManager()->GetPreferredPos(*creature);
    long lastFrame = CWorld::GetFrame();
    if (IsStillRunnable(true)) {
        CTCCreatureNavigation* navigation;
        do {
            if (IsEnemyCreatureInCombatPosition())
                return true;
            if (!PBrain->PCreature->IsInMeleeAsAttacker())
                return false;
            CThingCreatureBase* me = PBrain->PCreature;
            unsigned __int64 uid = me->UID;
            if ((uid + CWorld::GetFrame()) % 5 == 0 || CWorld::GetFrame() - lastFrame > 6) {
                CThingCreatureBase* self = PBrain->PCreature;
                CWorld* w = &GetWorld();
                pos = w->GetPCombatManager()->GetPreferredPos(*self);
                lastFrame = CWorld::GetFrame();
            }
            PBrain->PCreature->GetInterface(&navigation, 7);
            long result = AIAction_MoveToPosProximity(ACTION_REPEAT_CALLBACK, pos, 0.5f, arrived, AI_MOVEMENT_RUNNING, true, false, true, ((CThing*)PEnemy.GetPItem()), false, 0.0f);
            if (result == 3) {
                if (PBrain->PCreature->IsInMeleeAsAttacker()) {
                    CThingCreatureBase* self = PBrain->PCreature;
                    CWorld* w = &GetWorld();
                    w->CombatManager->SetAttackerProngAsInvalid(*self);
                }
            } else if (result != 4 && result != 2)
                return false;
        } while (IsStillRunnable(true));
    }
    return true;
}