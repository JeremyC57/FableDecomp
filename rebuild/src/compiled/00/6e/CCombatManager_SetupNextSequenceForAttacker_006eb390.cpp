// CCombatManager::SetupNextSequenceForAttacker(CCombatantInfo& info) -- reset the attacker's sequences, refuse an attacker whose primary-slot weapon does not fit (a ranged-weapon creature on the rotating ring needs a projectile weapon, a creature whose def demands it needs a melee weapon), pick the best sequence against the defender (CurrentSequence), and for a melee or break-into-melee sequence mark the attacker as the defender's last attacker and apply its combat block response (stopping if that ends its attack); any non-melee sequence then says its battle speech
// Leaf: ?SetupNextSequenceForAttacker@CCombatManager@@AAEXAAUCCombatantInfo@@@Z
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 004365b0: ?LowerBound@CInterfaceMap@@QBEPBUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z; 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006EB390, 622 bytes (624 with padding), `ret 4`.
// Callees: CCombatManager::PerformSequenceReset 0x006EA2C0, the combatant map's find 0x006F0250, CCombatManager::
//   IsCreatureOnRotatingCombatRing 0x006E9700 (catalogued "CCombatWheel_ValidateSequencePosition"; name as the landed
//   0x006EA2C0), GetBestSequenceIndexAttackerOnDefender 0x006EAE20, CThingCreatureBase 0x00662400 / 0x006623F0 (the
//   +0xE0 record's +0xE0 / +0xD8 words; FableWin.pdb's long-returning ranged/melee getters) and IsInMeleeAsAttacker
//   0x00662410, CTCCarrying::GetThingInPrimarySlot 0x006A1440, CTCWeapon::IsProjectileWeapon 0x005DAA40 / IsMeleeWeapon
//   0x005DAA00, the combat component's 0x00733CF0 (catalogued ApplyBlockResponse), CombatDialogueManager::
//   GetBestSpeechForCreature 0x008AF990 / SaySpeech 0x008AFC40, CBaseIntelligentPointer ctor 0x00A01B10 / GetPItem
//   0x00A01B50 / SetPItem 0x00A01B90 / dtor 0x00A01C10 (CIntelligentPointer<CThing> vtable 0x01238C6C), CVectorMap::
//   LowerBound 0x0040F020 (non-const, the 0x30 combat lookup) / 0x004365B0 (const, the 0x46 / 0x48 lookups), the
//   sequence's virtual slots 7 (+0x1C IsMeleeSequence, 0x006F0700) and 8 (+0x20 IsBreakIntoMeleeSequence, 0x006F0710).
// Shape (rescue R282s4): two levers.
//   (1) The def's AddRef/Release are inline CThingDef members called from CDefPointer's copy ctor and dtor: retail's
//       `ecx` inc temp in the GetDef copy and with it the entry assignment (esi creature, edi this-then-weapon, ebx def,
//       ebp info).
//   (2) The 0x30 combat component is fetched through the out-pointer GetInterface template (`CTCCombat* combat;
//       if (attacker->GetInterface(&combat, 0x30))`, the template 0x008CDA30 uses). Its out-pointer store leaves no
//       instruction behind but sits inside the sequence local's live range, which drops the sequence below the cached
//       `this`: VC7.1 reloads `this` into ebx at the GetBestSequenceIndex call and keeps it to the end, with the
//       sequence in ebp. The HasTC + GetTC chain (same instructions) gives the sequence ebx and re-reads `this` from its
//       slot twice (625 bytes). Probes: one extra instruction anywhere inside the sequence's range flips the
//       allocation; instructions after its last use, extra `this` uses, condition shapes (||, &&-goto, nesting, a bool
//       local), API spellings and intelligent-pointer models do not. Duplicating the PLastAttacker assignment into
//       if / else-if arms flips it too, but VC7.1's cross-jump of the arms schedules the merged SetPItem setups
//       lea-first where retail is push-first (622 bytes, 14 lines).
//   Slot 8 is IsBreakIntoMeleeSequence: every CCombatSequence vtable holds 0x006F0710 right after IsMeleeSequence
//   0x006F0700 (labels_rtti_port); the landed 0x006EB600 calls it "IsRangedSequence".
// Layout: local model (retail CCombatantInfo as the landed 0x006E97F0: Parent +0, Attacked +4, CurrentSequence +0x24,
//   CombatSequences +0x28, PLastAttacker +0x5c); CCombatManager Combatants +0x10, DialogueManager +0x38 (PDB +0x40: two
//   12-byte maps); CThing UniqueID +0x18, interface bitset +0x20 / map +0x44, def +0x70, dead flag +0x91 bit 0;
//   CCreatureDef flag byte +0x148.
// Name fix (agentNF6 2026-11-10): CCombatManager::IsCreatureOnOuterRing 0x006E9700 is ?IsCreatureOnOuterRing@CCombatManager@@QBE_NABVCThingCreatureBase@@@Z (Ego_r.pdb / FableWin.pdb), was IsCreatureOnRotatingCombatRing.
// Name fix (NF199, 2026-11-20, q4389): the invented CCombatantMap stand-in is replaced by the STLport map<unsigned __int64,
//   CCombatantInfo> (stlport/fable_map.h); find's out-of-line _M_find<unsigned __int64> 0x006F0250 is declared only (FABLE_RETAIL_STLP_TREE_MFIND_DECL), so the call binds the self row's member-template spelling.
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#include "stlport/fable_map.h"
#include "fable_compiler.h"
class CTCBase;
class CBaseObject { public:};
class CThing;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CThingDef {
    virtual void v00();
    virtual void Destroy();                               // slot 1
    long RefCount;                                        // +0x04
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) Destroy(); }
};
class CCreatureDef : public CThingDef { public:
    unsigned char _pad08[0x148 - 0x08];
    unsigned char Flags148;                               // +0x148 (bit 5: a melee attacker needs a melee weapon)
};
template<class T> class CDefPointer { public:
    T* Data;
    CDefPointer(const CDefPointer& other) : Data(other.Data) { if (Data) Data->AddRef(); }
    ~CDefPointer() { if (Data) Data->Release(); }
    T* operator->() const { return Data; }
};

class CTCCarrying { public:
    CThing* GetThingInPrimarySlot() const;                // 0x006A1440
};
class CTCWeapon { public:
    bool IsProjectileWeapon() const;                      // 0x005DAA40
    bool IsMeleeWeapon() const;                           // 0x005DAA00
};
// Naming (NF480 gen, 2026-11-28): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / both PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00733CF0 ?UpdateGetHitCounterAttack@CTCCombat@@QAEXABVCThingCreatureBase@@@Z (was ?ApplyBlockResponse@CTCCombat@@QAEXPAVCThing@@@Z)
class CThingCreatureBase;
class CTCCombat { public:
 public: void UpdateGetHitCounterAttack(CThingCreatureBase const&); };

class CThing : public CBaseObject { public:
    unsigned char _pad00[0x18];
    unsigned __int64 UniqueID;                            // +0x18
    unsigned long UsingComponents[9];                     // +0x20
    CInterfaceMap Components;                             // +0x44
    unsigned char _pad54[0x1c];
    CDefPointer<CCreatureDef> Def;                        // +0x70
    unsigned char _pad74[0x91 - 0x74];
    unsigned char Flags91;                                // +0x91 bit 0: dead
    unsigned __int64 GetUID() const { return UniqueID; }
    CDefPointer<CCreatureDef> GetDef() const { return Def; }
    FABLE_FORCEINLINE unsigned long HasTC(long type) const { return UsingComponents[type >> 5] & (1UL << (type & 31)); }
    template<class T> FABLE_FORCEINLINE T* GetConstTC(long interfaceType) const
    {
        long type = interfaceType;
        const CInterfaceMap* map = &Components;
        const CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
        return (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType)
    {
        if (UsingComponents[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            CInterfaceMap* map = &Components;
            CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};
class CThingCreatureBase : public CThing { public:
    long GetRangedWeaponDef() const;                      // 0x00662400
    long GetMeleeWeaponDef() const;                       // 0x006623F0
    bool IsInMeleeAsAttacker() const;                     // 0x00662410
};

struct CBaseIntelligentPointer {
    CBaseIntelligentPointer();                            // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                   // 0x00A01C10
    CBaseObject* GetPItem() const;                        // 0x00A01B50
    void SetPItem(CBaseObject* item);                     // 0x00A01B90
    CBaseObject* PData;                                   // +0x04
};
template<class T> class CIntelligentPointer : public CBaseIntelligentPointer { public:   // vtable 0x01238C6C for CThing
    CIntelligentPointer() {}
    CIntelligentPointer(T* item) { SetPointer(item); }
    CIntelligentPointer& operator=(const CIntelligentPointer& other) { SetPointer(other.GetPointer()); return *this; }
    T* operator->() const { return GetPointer(); }
    T* GetPointer() const { return static_cast<T*>(GetPItem()); }
    void SetPointer(T* item) { SetPItem(item); }
};

class CCombatSequenceBase { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06();
    virtual bool IsMeleeSequence() const;                 // slot 7 (+0x1C), 0x006F0700
    virtual bool IsBreakIntoMeleeSequence() const;        // slot 8 (+0x20), 0x006F0710
};
struct CSequencePointer {                                 // CCountedPointer<CCombatSequenceBase>
    CCombatSequenceBase* Object;
    void* Count;
};
template<class T> struct CRetailVector {                  // STLport vector, 12 bytes
    T* first;
    T* last;
    T* end_of_storage;
};
class CAttackingCombatantInfo { public:                          // retail 0x30 bytes
    CThingCreatureBase* Attacked;                         // +0x00
    long AttackerNumber;                                  // +0x04
    long CombatWheelRingIndex;                            // +0x08
    bool PreferredAttackDollySet;                         // +0x0c
    long PreferredAttackDollyTimer;                       // +0x10
    float PreferredAttackDollyVector[2];                  // +0x14
    bool UsingCombatWheel;                                // +0x1c
    long CurrentSequence;                                 // +0x20
    CRetailVector<CSequencePointer> CombatSequences;      // +0x24
};
struct CCombatantInfo {
    CThingCreatureBase* Parent;                           // +0x00
    CAttackingCombatantInfo AttackerInfo;                 // +0x04
    unsigned char Attackers[0x0c];                        // +0x34
    unsigned char CombatWheel[0x0c];                      // +0x40
    float LastVictimWheelUpdatePos[3];                    // +0x4c
    long LastWheelUpdateWorldFrame;                       // +0x58
    CIntelligentPointer<CThing> PLastAttacker;            // +0x5c
};
class CCombatManager;
class CombatDialogueManager { public:
    unsigned long GetBestSpeechForCreature(const CThingCreatureBase& speaker, const CThingCreatureBase& target,
                                           const CCombatManager& manager) const;   // 0x008AF990
    bool SaySpeech(CThingCreatureBase& speaker, unsigned long speech);   // 0x008AFC40
};
class CCombatManager { public:
    virtual void v00();
    unsigned char _sequences[0xc];                        // +0x04 RegisteredCombatSequences
    std::map<unsigned __int64, CCombatantInfo> Combatants;                             // +0x10
    bool CombatStrafeTurningEnabled;                      // +0x1c
    void* World;                                          // +0x20
    unsigned char _pad24[0x38 - 0x24];
    CombatDialogueManager DialogueManager;                // +0x38
    CCombatantInfo& GetCombatantInfo(const CThingCreatureBase& creature) { return Combatants.find(creature.GetUID())->second; }
    private: void PerformSequenceReset(CThingCreatureBase& creature); public:   // 0x006EA2C0 (NF308: AAE, both PDBs)
    bool IsCreatureOnOuterRing(const CThingCreatureBase& creature) const;   // 0x006E9700
private:   // FableWin.pdb + Ego_r.pdb: private const ?GetBestSequenceIndexAttackerOnDefender@CCombatManager@@ABEJABUCCombatantInfo@@0@Z (NF237)
    long GetBestSequenceIndexAttackerOnDefender(const CCombatantInfo& attacker, const CCombatantInfo& defender) const;   // 0x006EAE20
public:
    private:
    void SetupNextSequenceForAttacker(CCombatantInfo& info);
    public:
};

void CCombatManager::SetupNextSequenceForAttacker(CCombatantInfo& info)
{
    CThingCreatureBase* defender = info.AttackerInfo.Attacked;
    CThingCreatureBase* attacker = info.Parent;
    const CCreatureDef* def = attacker->GetDef().Data;
    CThingCreatureBase& attacked = *info.AttackerInfo.Attacked;
    CCombatantInfo& defenderInfo = GetCombatantInfo(attacked);
    PerformSequenceReset(*attacker);
    CThing* weapon = 0;
    if (attacker->HasTC(0x46))
        weapon = attacker->GetConstTC<CTCCarrying>(0x46)->GetThingInPrimarySlot();
    if (IsCreatureOnOuterRing(*attacker)) {
        if (attacker->GetRangedWeaponDef() > 0) {
            if (weapon == 0 || (weapon->Flags91 & 1) || !weapon->HasTC(0x48))
                return;
            if (!weapon->GetConstTC<CTCWeapon>(0x48)->IsProjectileWeapon())
                return;
        }
    } else if (def->Flags148 & 0x20) {
        if (attacker->GetMeleeWeaponDef() > 0) {
            if (weapon == 0 || (weapon->Flags91 & 1) || !weapon->HasTC(0x48))
                return;
            if (!weapon->GetConstTC<CTCWeapon>(0x48)->IsMeleeWeapon())
                return;
        }
    }
    long index = GetBestSequenceIndexAttackerOnDefender(info, defenderInfo);
    info.AttackerInfo.CurrentSequence = index;
    if (index < 0)
        return;
    CCombatSequenceBase* sequence = info.AttackerInfo.CombatSequences.first[index].Object;
    if (sequence->IsMeleeSequence() || sequence->IsBreakIntoMeleeSequence()) {
        defenderInfo.PLastAttacker = CIntelligentPointer<CThing>(attacker);
        CTCCombat* combat;
        if (attacker->GetInterface(&combat, 0x30)) {
            reinterpret_cast<CTCCombat*>(combat)->UpdateGetHitCounterAttack(*reinterpret_cast<CThingCreatureBase const*>(defender));
            if (!attacker->IsInMeleeAsAttacker())
                return;
        }
    }
    if (!sequence->IsMeleeSequence()) {
        unsigned long speech = DialogueManager.GetBestSpeechForCreature(*attacker, attacked, *this);
        if (speech)
            DialogueManager.SaySpeech(*attacker, speech);
    }
}