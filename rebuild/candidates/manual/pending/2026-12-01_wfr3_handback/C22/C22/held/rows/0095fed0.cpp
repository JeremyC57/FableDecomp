// CAIStateGroup_DeedReactionRoot::IsStillValid() const -- the reaction stays valid while its reactee is alive (and, for hero-only reactions, still the hero) unless the creature has a pending deed of another type that the reactee ranks above the one being reacted to
// Leaf: ?IsStillValid@CAIStateGroup_DeedReactionRoot@@UBE_NXZ
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// Retail: Fable.exe (TLC, VC7.1) @ 0x0095FED0; SW2 sweep (advisor/0095fed0/probe/a2.cpp).
// Layout: the base follows engine/CAIStateGroupBase.h (PBrain +4), modelled locally; Reactee CIntelligentPointer<CThing> +0x14,
//   DeedType +0x1c, OnlyReactToHero +0x24.
#include "fable_compiler.h"
// wfr3 C22 (u5): the interface-0x51 component's getter is the PDB ?PeekPDeedEffectsDef@CTCHeroOpinionDeedLog@@QBE?AV?$CDefPointer@$$CBVCOpinionDeedEffectsDef@@@@W4EOpinionDeedType@@@Z
//   (Ego_r / FableWin; retail 0x006C5630, the target's own landed self) for the row-local GetDeedEffectsDef(long) stand-in: engine/CTCHeroOpinionDeedLog.h
//   (FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS), engine/CDefPointer.h and engine/COpinionDeedEffectsDef.h (ReactionPriority +0x50) replace the
//   row-local CIVCountedObject / CDefPointer / COpinionDeedEffectsDef / CTCHeroOpinionDeedLog models; engine/ETCInterfaceType.h the empty enum.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_map.h"
#include "engine/CDefPointer.h"
#include "engine/COpinionDeedEffectsDef.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
class CThing { public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];             // +0x20
    CInterfaceMap m_interfaces;                 // +0x44
    unsigned char _pad9[0x3d];
    unsigned char m_flags91;                    // +0x91 bit 0: dead
    bool TestTC(long interfaceType) const { return (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) != 0; }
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
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** ppOut, long interfaceType) const
    {
        if (m_presentBits[interfaceType >> 5] & (1UL << (interfaceType & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)(interfaceType);
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->end() || interfaceType < it->first)
                it = map->end();
            *ppOut = (T*)it->second;
            return true;
        }
        return false;
    }
};
class CBaseObject;
struct CBaseIntelligentPointer {
    virtual void v00();
    CThing* m_pItem;
    CBaseObject* GetPItem() const;                   // 0x00A01B50
    const CThing* GetPItemConst() const { return ((CThing*)GetPItem()); }
};
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    CThing* item = ((CThing*)p.GetPItem());
    return item != 0 && !(item->m_flags91 & 1);
}
class CPlayer { public:
    unsigned char _pad[0x714];
    CBaseIntelligentPointer CharacterThing;     // +0x714
    const CBaseIntelligentPointer& GetCharacterThing() const { return CharacterThing; }
};
class CWorld { public:
    unsigned char _pad[0x74];
    CPlayer* PMainPlayer;                       // +0x74
};
class COpinionDeed { public: long Type; };
class CTCCreatureOpinionOfHero { public:               // interface 0x4f
    const COpinionDeed* GetHeadPendingDeed();   // 0x00683770 (Ego_r 0x00591380 + FableWin 0x01F472F0: const COpinionDeed*; NF33)
};
class CAIBrain { public:
    unsigned char _pad[0x18];
    CThing* Creature;                           // +0x18
};
class CAIStateGroupBase { public:
    virtual ~CAIStateGroupBase();
    CAIBrain* PBrain;                           // +0x04
    unsigned char _pad[0xc];
protected:
    const CWorld& PeekWorld() const;    // 0x008FCFA0
public:
};
struct CAIStateGroup_DeedReactionRoot : CAIStateGroupBase {
    CBaseIntelligentPointer Reactee;            // +0x14
    long DeedType;                              // +0x1c
    long _20;
    bool OnlyReactToHero;                       // +0x24
    virtual bool IsStillValid() const;
};

bool CAIStateGroup_DeedReactionRoot::IsStillValid() const
{
    CThing* hero = ((CThing*)PeekWorld().PMainPlayer->GetCharacterThing().GetPItem());
    if (IS_THING_ALIVE(Reactee) && (!OnlyReactToHero || hero == ((CThing*)Reactee.GetPItem()) || hero == 0)) {
        CTCHeroOpinionDeedLog* reactions;
        if (Reactee.GetPItemConst()->GetInterface(&reactions, 0x51)) {
            CTCCreatureOpinionOfHero* opinion;
            PBrain->Creature->GetInterface(&opinion, 0x4f);
            const COpinionDeed* deed = opinion->GetHeadPendingDeed();
            if (deed && deed->Type != DeedType && reactions->PeekPDeedEffectsDef((EOpinionDeedType)deed->Type)->ReactionPriority < reactions->PeekPDeedEffectsDef((EOpinionDeedType)DeedType)->ReactionPriority)
                return false;
        }
        return true;
    }
    return false;
}