// CContextSensitiveItemDef::TargetCreatureLikelyToReactToDeed(CThingPlayerCreature*, CThingAICreature*, EOpinionDeedType) const -- false when the target is busy (0x1F component), does not react to this deed (0x4F reaction table), is not in
// Leaf: ?TargetCreatureLikelyToReactToDeed@CContextSensitiveItemDef@@ABE_NPBVCThingPlayerCreature@@PBVCThingAICreature@@W4EOpinionDeedType@@@Z
// Plan phase 2 (2026-11-04), CVectorMap wave (stand-in map): the local stand-in map class (and its same-TU LowerBound body) replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<ETCInterfaceType,CTCBase*,CKeyPairCompareLess<..> > derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D; the same-TU noinline LowerBound is the header's); entries read as pair first/second, the map end through end(). Spellings unified: 004365b0: ?LowerBound@CInterfaceMap@@QBEPBUSEntry@1@PBJ@Z -> ?LowerBound@?$CVectorMap@W4ETCInterfaceType@@PAVCTCBase@@V?$CKeyPairCompareLess@W4ETCInterfaceType@@PAVCTCBase@@@@@@QBEPBU?$pair@W4ETCInterfaceType@@PAVCTCBase@@@std@@ABW4ETCInterfaceType@@@Z
// Grade: RELOCATION_MATCH -- ternary GetInterface store (landed 0x007A0490 form) frees ebp (retail reloads deed from its slot); same-TU const LowerBound stand-in (landed 0x008330D0 idiom) and local CDefPointer model kept: the engine CDefPointer header version grades 453v457
// SG_DEED_REACTION_ROOT, or (for deed-reaction item types 1..0x5B) has an idle 0x0F component and the hero's CTCHeroOpinionDeedLog (0x51)
// deed-effects def for this deed lacks AllowSpeechOnNonPureAISpeaker (+0x7D bit 0); otherwise true
// Layout: CContextSensitiveItemDef ExtraData2 +0x38 (Ego_r.pdb = retail); CThing interface bitset +0x20, map +0x44.
// Shape: the const interface lookups use a same-TU const LowerBound stand-in (0x004365B0, the landed 0x008330D0 idiom);
//   the hero's deed def is a by-value CDefPointer, a conditionally constructed temporary inside the final test.
#include "fable_compiler.h"
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CCharString { public:
    void* PStringData;
    CCharString(const char* text, long length = -1);  // 0x0099EBF0
    ~CCharString();                                   // 0x0099EAE0
};
enum EOpinionDeedType { OPINION_DEED_TYPE_NONE = 0 };
class CDefPointeeBase { public:
    virtual void v000();
    virtual void DestroyDef() const;                  // slot 1
    void Release() const
    {
        if (--m_refCount == 0)
            DestroyDef();
    }
    mutable long m_refCount;                          // +4
};
class COpinionDeedEffectsDef : public CDefPointeeBase { public:    // retail (STLport) layout, 0x20 below Ego_r.pdb
    unsigned char _pad08[0x7d - 8];
    bool AllowSpeechOnNonPureAISpeaker : 1;           // +0x7d bit 0
};
template<class T> class CDefPointer { public:
    T* Object;
    ~CDefPointer()
    {
        if (Object)
            Object->Release();
    }
    T* operator->() const { return Object; }
};
struct CTC1F {                                        // interface 0x1F on the target
    unsigned char _pad00[0x18];
    bool          Flag18;                             // +0x18
    unsigned char _pad19[3];
    long          Level1C;                            // +0x1c
};
struct CTC4F {                                        // interface 0x4F on the target
    unsigned char  _pad00[0x3c];
    unsigned char* ReactsToDeed;                      // +0x3c, indexed by EOpinionDeedType
};
struct CTC0F {                                        // interface 0x0F on the target
    unsigned char _pad00[0x34];
    bool          Busy;                               // +0x34
};
class CTCHeroOpinionDeedLog { public:                        // interface 0x51 on the hero
    CDefPointer<const COpinionDeedEffectsDef> PeekPDeedEffectsDef(EOpinionDeedType deed) const;   // 0x006C5630
};
class CThing {
public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                   // +0x20 interface-present bitset
    CInterfaceMap m_interfaces;                       // +0x44
    template <class T> FABLE_FORCEINLINE bool GetInterface(const T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound((const ETCInterfaceType&)type);
            *ppOut = (const T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};
class CThingPlayerCreature : public CThing {};
class CThingAICreature : public CThing {
public:
    // Link-first (LF6, 2026-12-20, lead from LF5_AISTATE_1): 0x008302C0 is Ego_r.pdb 0x005370E0 + FableWin.pdb 0x01D763A0
    // ?IsStateGroupPresentAndEnabled@CThingAICreature@@QBE_NABVCCharString@@@Z (the landed row's self); was the made-up IsInScriptGroup.
    bool IsStateGroupPresentAndEnabled(const CCharString& group) const;   // 0x008302C0
};
class CContextSensitiveItemDef { public:
    unsigned char _pad00[0x28];
    long Type;                                        // +0x28
    long Priority;                                    // +0x2c
    long SlotIndex;                                   // +0x30
    long ExtraData1;                                  // +0x34
    long ExtraData2;                                  // +0x38
private:
    bool TargetCreatureLikelyToReactToDeed(const CThingPlayerCreature* player, const CThingAICreature* target,
                                           EOpinionDeedType deed) const;
};

// Naming (NF443 gen, 2026-11-25): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x007122C0 ?IsActionListEmpty@CTCScriptedControl@@QBE_NXZ (was ?IsRunning@CTC1F@@QBE_NXZ)
class CTCScriptedControl { public: bool IsActionListEmpty() const; };
bool CContextSensitiveItemDef::TargetCreatureLikelyToReactToDeed(const CThingPlayerCreature* player, const CThingAICreature* target,
                                                                 EOpinionDeedType deed) const
{
    const CTC1F* c1f;
    const CTC4F* c4f;
    if ((target->GetInterface(&c1f, 0x1f) && (c1f->Flag18 || !reinterpret_cast<const CTCScriptedControl*>(c1f)->IsActionListEmpty()) && c1f->Level1C >= 4) ||
        (target->GetInterface(&c4f, 0x4f) && !c4f->ReactsToDeed[deed]))
        return false;
    if (!target->IsStateGroupPresentAndEnabled("SG_DEED_REACTION_ROOT"))
        return false;
    const CTCHeroOpinionDeedLog* c51 = 0;
    player->GetInterface(&c51, 0x51);
    if (ExtraData2 > 0 && ExtraData2 < 0x5c) {
        const CTC0F* c0f;
        if (target->GetInterface(&c0f, 0xf) && !c0f->Busy && (!c51 || !c51->PeekPDeedEffectsDef(deed)->AllowSpeechOnNonPureAISpeaker))
            return false;
    }
    return true;
}
// Naming (NF494, 2026-11-29): self ?TargetCreatureLikelyToReactToDeed@CContextSensitiveItemDef@@QBE_NPAVCThingPlayerCreature@@PAVCThingAICreature@@W4EOpinionDeedType@@@Z -> ?TargetCreatureLikelyToReactToDeed@CContextSensitiveItemDef@@ABE_NPBVCThingPlayerCreature@@PBVCThingAICreature@@W4EOpinionDeedType@@@Z (private, pointers to const: both PDB sets; engine/CContextSensitiveItemDef.h already declares it; R489-3 const family); binder unit of Codex row 0x00850A80.
