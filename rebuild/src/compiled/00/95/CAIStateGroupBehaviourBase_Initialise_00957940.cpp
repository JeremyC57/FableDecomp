// CAIStateGroupBehaviourBase::Initialise(brain, creature, priorityValue, priority, name) -- base Initialise, then cache the creature's perception (0x34), opinion-of-hero (0x4F) and creature-mode (0x31) components and run the slot-14 hook
// Leaf: ?Initialise@CAIStateGroupBehaviourBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00957940, length 216 bytes (`ret 14h`).
// Name fix (PLAN3 S2_LV1; T3 nf476): the priority is the MS forward enum EScriptAIPriority (Ego_r + FableWin), so the self is
//   ?Initialise@CAIStateGroupBehaviourBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z (was `...JJABVCCharString@@@Z`, a `long` priority) and the base call binds the 0x008FCEC0 self
//   ?Initialise@CAIStateGroupBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JW4EScriptAIPriority@@ABVCCharString@@@Z (was ?Initialise@CAIStateGroupBase@@UAEXAAVCAIBrain@@AAVCThingAICreature@@JJABVCCharString@@@Z). Bytes unchanged.
// Callees: CAIStateGroupBase::Initialise(CAIBrain&, CThingAICreature&, long, EScriptAIPriority, const CCharString&)
// @ 0x008FCEC0, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound const @ 0x004365B0 (0x34, 0x4F) and non-const @ 0x0040F020
// (0x31), own virtual slot 14 (+0x38).
// Shape: no named locals, so every lookup key lives in the dead `name` parameter slot; PBrain is cached in ebx while the
// creature is re-read after each member store. Layout: Ego_r.pdb CAIStateGroupBehaviourBase = retail
// (PTCPerception +0x1c, PTCOpinion +0x20, PTCCreatureMode +0x24).
#include "fable_compiler.h"
class CTCBase;
class CCharString;
class CThingAICreature;
enum EScriptAIPriority;                                     // MS forward enum (int-sized)

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing
{ public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                 // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                     // +0x44

    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    FABLE_FORCEINLINE CTCBase* GetTC(long type)
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(key);
        if (it == map->end() || type < it->first)
            it = map->end();
        return it->second;
    }
    FABLE_FORCEINLINE CTCBase* GetTCConst(long type) const
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(key);
        if (it == map->end() || type < it->first)
            it = map->end();
        return it->second;
    }
};

class CAIBrain
{ public:
    unsigned char _pad[0x18];
    CThing* Creature;                               // +0x18
};

class CTCPerceiveThing;
class CTCCreatureOpinionOfHero;
class CTCCreatureModeManager;

class CAIStateGroupBase
{ public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void OnInitialised();                   // slot 14 (+0x38)
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long value, EScriptAIPriority priority,
                            const CCharString& name);    // 0x008FCEC0
    CAIBrain* PBrain;                               // +0x04
    unsigned char _pad08[0x0c];                     // +0x08
};

struct CAIStateGroupBehaviourBase : CAIStateGroupBase
{
    unsigned char PTargetThing[8];                  // +0x14 CIntelligentPointer<const CThing>
    CTCPerceiveThing* PTCPerception;                // +0x1c
    CTCCreatureOpinionOfHero* PTCOpinion;           // +0x20
    CTCCreatureModeManager* PTCCreatureMode;        // +0x24
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long value, EScriptAIPriority priority,
                            const CCharString& name);
};

void CAIStateGroupBehaviourBase::Initialise(CAIBrain& brain, CThingAICreature& creature, long value, EScriptAIPriority priority,
                                            const CCharString& name)
{
    CAIStateGroupBase::Initialise(brain, creature, value, priority, name);
    CAIBrain* b = PBrain;
    if (b->Creature->HasTC(0x34))
        PTCPerception = (CTCPerceiveThing*)b->Creature->GetTCConst(0x34);
    if (b->Creature->HasTC(0x4f))
        PTCOpinion = (CTCCreatureOpinionOfHero*)b->Creature->GetTCConst(0x4f);
    if (b->Creature->HasTC(0x31))
        PTCCreatureMode = (CTCCreatureModeManager*)b->Creature->GetTC(0x31);
    OnInitialised();
}