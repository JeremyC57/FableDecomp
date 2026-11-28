// CAIStateGroup_DeedReactionRoot::OnReplace() -- after a delivered reaction to a real deed, record the deed's reaction flags and frame on the creature's reaction component and maybe give the reacting thing a tutorial (a virtual deed only remembers its id); then cancel the speech bookkeeping and stop the creature talking
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local CInterfaceMap stand-in (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 0040f020: ?LowerBound@CInterfaceMap@@QAEPAUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QAEPAU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z; 004365b0: ?LowerBound@CInterfaceMap@@QBEPBUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00960760, 592 bytes. ?OnReplace@CAIStateGroup_DeedReactionRoot@@UAEXXZ (Ego_r.pdb).
// Callees: CInterfaceMap lower_bound 0x0040F020 / const 0x004365B0, CTCDeedEffects::GetDeedEffectsDef 0x006C5630,
//   CTCBase::GetWorld 0x00686A70, CWorld::GetWorldFrame 0x0049D870, CTCTutorial::IsActive 0x006CFE80 /
//   CTCWife::InitiateDivorce 0x006CEF20, CTCHero::GiveTutorialForCategory 0x006C9FA0, CAIStateGroupBase::GetWorld 0x008FCFC0,
//   ReleaseDeedSpeech 0x006FEAE0, CTCTalk::StopCurrentSpeech 0x006E2E60, CBaseIntelligentPointer::GetPItem 0x00A01B50.
// Layout: PDB state-group fields ThingReactingTo +0x14 .. DeliveredSpeech +0x35; brain creature +0x18; retail CThing
//   interface bitset +0x20, map +0x44, dead flag +0x91 bit 0; deed effects def RefCount +4, SpeechReaction +0x7c bit 7;
//   reaction component ReactionFrame +0x0c, Reacted/SpeechReacted +0x340/+0x341; world PSpeech +0x74 (all from retail operands).
// Shape: HasTC forceinline (bitset test inline); deed-effects def SpeechReaction is a bit-field so the sign test is
//   `test cl,cl; jns`; CDefPointer release is a member Release() with --RefCount; the speech release names
//   `CWorldObject* world = GetPWorld()` first so the call precedes the argument pushes.
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
struct CDeedEffectsDef {
    virtual void v00();
    virtual void Destroy();                     // slot 1
    long RefCount;                              // +0x04
    unsigned char _pad08[0x7c - 8];
    unsigned char Flags7cLow : 7;               // +0x7c
    unsigned char SpeechReaction : 1;           // +0x7c bit 7
    void Release() { if (--RefCount == 0) Destroy(); }
};
template<class T> class CDefPointer { public:
    T* Object;
    ~CDefPointer() { if (Object) Object->Release(); }
    T* operator->() const { return Object; }
};
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad54[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    FABLE_FORCEINLINE CTCBase* GetTC(long type)
    {
        long key = type;
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)key);
        return (it == map->end() || type < it->first ? map->end() : it)->second;
    }
    FABLE_FORCEINLINE const CTCBase* GetTC(long type) const
    {
        long key = type;
        const CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)key);
        return (it == map->end() || type < it->first ? map->end() : it)->second;
    }
};
class CThingCreatureBase : public CThing { public:
};
class CWorld { public: static long __fastcall GetFrame(); };   // 0x0049D870
struct CTCDeedReaction {                        // interface 0x4F
    unsigned char _pad00[0x0c];
    unsigned long ReactionFrame;                // +0x0c
    unsigned char _pad10[0x340 - 0x10];
    bool Reacted;                               // +0x340
    bool SpeechReacted;                         // +0x341
};
struct CTCDeedEffects {                         // interface 0x51
    CDefPointer<CDeedEffectsDef> GetDeedEffectsDef(long deedType) const;   // 0x006C5630
};
struct CTCTutorial {                            // interface 0xD7 (0x006CFE80 is ?IsAttractedToHero@CTCWife@@QBE_NXZ: T3 nf303, left for its port)
    bool IsActive() const;                      // 0x006CFE80
};
// NF384: interface 0xD7 is CTCWife and 0x29 the hero: 0x006CEF20 is ?InitiateDivorce@CTCWife@@QAEXXZ (was CTCTutorial::OnDeedReactionDone),
//   0x006C9FA0 is ?GiveTutorialForCategory@CTCHero@@QAE_NW4ETutorialCategory@@_N@Z (was CTCTutorialGiver, long, void); Ego_r + FableWin.
#define FABLE_RETAIL_TUTORIAL_CATEGORIES_PASS26   // the shared ETutorialCategory enum (Ego_d TPI 0xCE58), as 0x005EE418
#include "engine/ETutorialCategory.h"
// Naming (NF481 gen): 0x006CFE80 ?IsAttractedToHero@CTCWife@@QBE_NXZ (was ?IsActive@CTCTutorial@@QBE_NXZ, MEMBER)
class CTCWife { public:                         // interface 0xD7
    void InitiateDivorce();                     // 0x006CEF20
public: bool IsAttractedToHero(void) const;  /* NF481: PDB member added to the row's model */ };
class CTCHero { public:                         // interface 0x29
    bool GiveTutorialForCategory(ETutorialCategory category, bool force);   // 0x006C9FA0
};
class CTCTalk { public:                                // interface 0x0F
    void StopCurrentSpeech();                   // 0x006E2E60
};
struct CSpeechManager {
    void ReleaseDeedSpeech(long deedType, long flag);   // 0x006FEAE0
};
struct CWorldObject {
    unsigned char _pad00[0x74];
    CSpeechManager* PSpeech;                    // +0x74
};
class CBaseObject;
class CBaseObjectPointer;
class CBaseIntelligentPointer {                       // vtable 0x0129C95C (Ego_r: vptr + PData, 8 bytes)
public:
    CBaseIntelligentPointer();                           // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                  // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject* item);                    // 0x00A01B90
private:
    CBaseObjectPointer* PData;                           // +0x04
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {
public:
    T* GetPItem() const { return (T*)CBaseIntelligentPointer::GetPItem(); }
    void SetPItem(T* item) { CBaseIntelligentPointer::SetPItem((CBaseObject*)item); }
};
FABLE_FORCEINLINE bool IS_THING_ALIVE(const CIntelligentPointer<CThing>& p)
{
    if (p.GetPItem() != 0) {
        if (!(p.GetPItem()->m_flags91 & 1))
            return true;
    }
    return false;
}
class CAIBrain { public:
    unsigned char _pad00[0x18];
    CThingCreatureBase* Creature;               // +0x18
};
class CAIStateGroupBase { public:
    virtual void v00();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad08[0x0c];
    CThingCreatureBase* GetCreature() const { return PBrain->Creature; }
protected:
    CWorld& GetWorld() const;   // 0x008FCFC0 (Ego_r.pdb ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ)
};
struct CAIStateGroup_DeedReactionRoot : CAIStateGroupBase {
    CIntelligentPointer<CThing> ThingReactingTo;    // +0x14
    long CurrentDeedType;                       // +0x1c
    long CurrentDeedHandle;                     // +0x20
    bool DeedIsVirtual;                         // +0x24
    unsigned char _pad25[0x28 - 0x25];
    unsigned long LastThingOpinionSourceUID[2]; // +0x28
    long LastOpinionSourceVirtualDeedID;        // +0x30
    bool DeliveredReaction;                     // +0x34
    bool DeliveredSpeech;                       // +0x35
    void OnReplace();
};

// Naming (NF442 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration (no layout; rulings r2/r3; q1: the PDB member keeps its protected / private access and a friend line gives the caller access):
//   0x00686A70 ?GetWorld@CTCBase@@IBEAAVCWorld@@XZ (was ?GetWorld@CTCDeedReaction@@QAEPAVCWorld@@XZ)
struct CAIStateGroup_DeedReactionRoot;
class CTCBase { protected: CWorld& GetWorld() const; friend struct CAIStateGroup_DeedReactionRoot; };
void CAIStateGroup_DeedReactionRoot::OnReplace()
{
    if (DeliveredReaction) {
        if (!DeedIsVirtual) {
            CThingCreatureBase* creature = GetCreature();
            CTCDeedReaction* reaction;
            if (creature->HasTC(0x4f))
                reaction = (CTCDeedReaction*)creature->GetTC(0x4f);
            if (IS_THING_ALIVE(ThingReactingTo)) {
                const CThing* thing = ThingReactingTo.GetPItem();
                const CTCDeedEffects* effects;
                if (thing->HasTC(0x51))
                    effects = (const CTCDeedEffects*)thing->GetTC(0x51);
                CDefPointer<CDeedEffectsDef> def = effects->GetDeedEffectsDef(CurrentDeedType);
                reaction->Reacted = true;
                if (def->SpeechReaction) {
                    reaction->Reacted = true;
                    reaction->SpeechReacted = true;
                }
                reaction->ReactionFrame = (&reinterpret_cast<const CTCBase*>(reaction)->GetWorld())->GetFrame();
                const CThingCreatureBase* me = GetCreature();
                if (me->HasTC(0xd7) && reinterpret_cast<const CTCWife*>(((const CTCTutorial*)me->GetTC(0xd7)))->IsAttractedToHero()) {
                    CThing* target = ThingReactingTo.GetPItem();
                    if (target->HasTC(0x29)) {
                        CTCHero* giver = (CTCHero*)target->GetTC(0x29);
                        if (giver)
                            giver->GiveTutorialForCategory(TUTORIAL_CATEGORY_FLIRTING, false);
                    }
                }
            }
        } else
            LastOpinionSourceVirtualDeedID = CurrentDeedHandle;
        if (CurrentDeedType == 0x59) {
            CThingCreatureBase* creature = GetCreature();
            if (creature->HasTC(0xd7)) {
                CTCWife* wife = (CTCWife*)creature->GetTC(0xd7);
                if (wife)
                    wife->InitiateDivorce();
            }
        }
    }
    if (DeliveredSpeech) {
        CWorldObject* world = (CWorldObject*)&GetWorld();
        world->PSpeech->ReleaseDeedSpeech(CurrentDeedType, 0);
    }
    CThingCreatureBase* creature = GetCreature();
    if (creature->HasTC(0x0f))
        ((CTCTalk*)creature->GetTC(0x0f))->StopCurrentSpeech();
}