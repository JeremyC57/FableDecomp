// Grade: RELOCATION_MATCH -- the PostDeed target through the PDB inline accessor CTCBase::GetParentThing() (retail loads ParentThing into eax after the deed-log pointer); was register allocation only
// CTCActionUseChest::OnActionUse(CThingCreatureBase* user) -- a creature uses a chest: start the open-chest action when the chest is shut and not busy, and when it is theft post a theft deed and apply the theft morality to the user
// Leaf: ?OnActionUse@CTCActionUseChest@@UAEXAAVCThing@@@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail 0x007EE8F0, 352 bytes, `ret 4` (vtable slot 10, +0x28; catalogued as vfunc_28). The landed callee
// CTCChest::GetOpenAnimationForCreature 0x00750240 names this caller as CTCActionUseChest::OnActionUse.
// Callees: the base use hook 0x007EAB90, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x004365B0 (const, the chest
// lookup) and 0x0040F020, CTCChest::GetOpenAnimationForCreature 0x00750240 (CCharString result),
// CCreatureAction_OpenChest ctor 0x007EE7E0, CThingCreatureBase::SetCurrentAction 0x006644F0, ~CBaseIntelligentPointer
// 0x00A01C10, ~CCreatureActionBase 0x00693EF0, ~CCharString 0x0099EAE0, CTCActionUseBase::IsThisTheft 0x007EACB0,
// CThing::GetPos 0x004C73D0, CTCHeroOpinionDeedLog::PostDeed 0x006C6990, CTCBase::GetDefinitionManager 0x006869D0,
// CTCHeroStats::SetMorality 0x0057C2E6.
// Layout: CTCBase ParentThing +4; CThing interface bitset +0x20, map +0x44; CTCChest Opening +0x1C / Closing +0x1E
// (descriptive); retail CCreatureAction_OpenChest 0xB0 bytes (base 0xA8 + PChest); the definition manager's hero
// def +0xDC with the theft morality delta +0xE0; CTCHeroStats morality +0x28.
// Shape: the chest comes from the out-parameter GetInterface (left unset when absent: retail then reads the shared key
// slot); the action is a temporary inside the SetCurrentAction call; the deed log (0x51) and hero stats (4) are HasTC +
// GetTC lookups sharing the map pointer and the key slot.
// Name fix (agentNF7 2026-11-10): the local CInterfaceMap stand-in replaced by the shared CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<...> > (engine/CVectorMap.h), so LowerBound binds the PDB spelling (0x0040F020 / const 0x004365B0).
#include "fable_compiler.h"
class CTCBase;
class CFaction;
class CThingAICreature;
class CThingCreatureBase;
#include "engine/C3DVector.h"
class CCharString { public:
    void* PStringData;
    ~CCharString();                                        // 0x0099EAE0
};
#include "engine/ETCInterfaceType.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;   // LowerBound 0x0040F020 / const 0x004365B0
class CThing {
public:
    C3DVector const& GetPos() const;   // 0x004C73D0 (Ego_r.pdb ?GetPos@CThing@@QBEABVC3DVector@@XZ)
private: public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                        // +0x20
    CInterfaceMap m_interfaces;                            // +0x44
    FABLE_FORCEINLINE unsigned long HasTC(long type) const { return m_presentBits[type >> 5] & (1UL << (type & 31)); }
    template <class T> FABLE_FORCEINLINE T* GetTC(long type)
    {
        long key = type;
        CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::value_type* it = map->LowerBound(reinterpret_cast<const ETCInterfaceType&>(key));
        return (T*)((it == map->end() || type < it->first) ? map->end() : it)->second;
    }
    template <class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            long type = interfaceType;
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(reinterpret_cast<const ETCInterfaceType&>(type));
            *ppOut = (T*)((it == map->end() || interfaceType < it->first) ? map->end() : it)->second;
            return true;
        }
        return false;
    }
};
class CCreatureActionBase { public:
    virtual ~CCreatureActionBase();   // slot 0 (retail scalar deleting dtor; was placeholder v00); 0x00693EF0
    unsigned char _body[0xa8 - 4];
};
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCreatureAction_OpenChest : public CCreatureActionBase { public:
    CBaseIntelligentPointer PChest;                        // +0xa8
    CCreatureAction_OpenChest(CThingCreatureBase& owner, CThing& chest, const CCharString& animation);   // 0x007EE7E0 (Ego_r.pdb)
};
class CThingCreatureBase : public CThing { public:
    bool SetCurrentAction(const CCreatureActionBase& action);   // 0x006644F0
};
class CTCChest { public:
    unsigned char _pad00[0x1c];
    bool          Opening;                                 // +0x1c
    bool          Open;                                    // +0x1d
    bool          Closing;                                 // +0x1e
    CCharString GetOpenAnimNameForCreature() const;       // 0x00750240
};
#include "engine/EOpinionDeedType.h"
enum EOpinionPostDeedType { };                            // values not in the shared headers (engine/fable_nscript_forward.h)
class CTCHeroOpinionDeedLog { public:
    long PostDeed(EOpinionDeedType deedType, const C3DVector& position, const CThing* target, CThingAICreature* victim,
                  EOpinionPostDeedType postType, bool b1, bool b2, const CFaction* faction, bool b3, long extra);   // 0x006C6990
};
class CTCHeroStats { public:
    unsigned char _pad00[0x28];
    long          Morality;                                // +0x28
    void SetMorality(long morality);                       // 0x0057C2E6
};
class CHeroStatsDef { public:
    unsigned char _pad00[0xe0];
    long          MoralityChangeOnTheftFromHome;           // +0xe0 (Ego_r.pdb +0xF4; descriptive pick of the theft deltas)
};
class CDefinitionManager { public: };
class CGameDefinitionManager : public CDefinitionManager { public:   // RTTI CGameDefinitionManager : CDefinitionManager
    const CHeroStatsDef& PeekHeroStatsDef() const { return *PHeroStatsDef; }   // FableWin.pdb QBE (inline: no call in retail)
    unsigned char _pad00[0xdc];
    const CHeroStatsDef* PHeroStatsDef;                    // +0xdc (descriptive name, shared engine/CGameDefinitionManager.h)
};
class CTCBase { public:                                    // the component base (members this row reads)
    virtual ~CTCBase();
    CThing* ParentThing;                                   // +0x04
    CThing& GetParentThing() { return *ParentThing; }      // Ego_r ?GetParentThing@CTCBase@@QAEAAVCThing@@XZ (inline)
protected:
    const CGameDefinitionManager& GetDefinitionManager() const;   // 0x006869D0 (Ego_r.pdb / FableWin.pdb IBE)
};
class CTCActionUseBase : public CTCBase { public:
    virtual void OnActionUse(CThing& user);                // 0x007EAB90 (Ego_r.pdb UAE)
    bool IsThisTheft() const;                              // 0x007EACB0 (Ego_r.pdb QBE)
};
class CTCActionUseChest : public CTCActionUseBase { public:
    virtual void OnActionUse(CThing& user);                // Ego_r.pdb ?OnActionUse@CTCActionUseChest@@UAEXAAVCThing@@@Z
};

void CTCActionUseChest::OnActionUse(CThing& thingUser)
{
    CTCActionUseBase::OnActionUse(thingUser);
    CThingCreatureBase* user = static_cast<CThingCreatureBase*>(&thingUser);
    CThing* thing = ParentThing;
    CTCChest* chest;
    thing->GetInterface(&chest, 0x3c);
    if (!chest->Opening && !chest->Closing)
        user->SetCurrentAction(CCreatureAction_OpenChest(*user, *thing, chest->GetOpenAnimNameForCreature()));
    if (IsThisTheft() && user->HasTC(0x51)) {
        CTCHeroOpinionDeedLog* log = user->GetTC<CTCHeroOpinionDeedLog>(0x51);
        log->PostDeed(OPINION_DEED_TYPE_CRIME_THEFT, ((CThing*)user)->GetPos(), &GetParentThing(), 0, (EOpinionPostDeedType)2, true, false, 0, false, 0);
        if (user->HasTC(4)) {
            CTCHeroStats* stats = user->GetTC<CTCHeroStats>(4);
            stats->SetMorality(GetDefinitionManager().PeekHeroStatsDef().MoralityChangeOnTheftFromHome + stats->Morality);
        }
    }
}