// CAIStateGroup_BanditKingThrowWeapons::IsRunnable() -- with a live hero, a boss component (0xAD) that is not on its final phase but is ready for a phase change, and the hero outside the throw radius (squared XY distance > 25.0f @ 0x0123003C): target the hero
// Leaf: ?IsRunnable@CAIStateGroup_BanditKingThrowWeapons@@MAE_NXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end().
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00961550, length 240 bytes.
// Callees: CAIStateGroupBase::GetPPlayerManager @ 0x008FCF90, CPlayerManager::GetMainPlayer @ 0x00449970, CPlayer::GetHeroThing
// @ 0x00487DC0, CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x0040F020 (type 0xAD = word 5 bit 13),
// CTCBoss::IsOnFinalPhase @ 0x007AEDE0, CTCBoss::IsReadyForPhaseChange @ 0x007AEE90, CThing::GetPos @ 0x004C73D0,
// CIntelligentPointer<CThingPlayerCreature>::CIntelligentPointer(CThingPlayerCreature*) @ 0x0048BD00 and ::operator= @ 0x0048BD20
// (both out of line in this TU), CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10.
// Shape: the boss component kept in esi (named local from the lookup); `d = dx*dx; d += dy*dy;` gives retail's X-term-first x87
// order (a single sum puts the Y term first); the pointer is a named local (a temporary reuses the ctor's eax); `> R` gives `test ah,41h ; jne`.
#include "fable_compiler.h"
#include "engine/C3DVector.h"


class CThing { public:
    unsigned char _pad[0x91];
    unsigned char m_flags91;                        // +0x91 bit 0: dead
    const C3DVector& GetPos() const;           // 0x004C73D0 (manifest "CVertexBufferWin32::DoSizeof" is propagated)
};
class CThingPlayerCreature : public CThing { };

class CPlayer
{ public:
    CThingPlayerCreature* GetPControlledCreature() const;   // 0x00487DC0
};

// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"

struct CBaseIntelligentPointer
{
    virtual void v00();
    CThing* m_pItem;                                // +0x04
    CBaseIntelligentPointer();                      // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                     // 0x00A01C10
    CThing* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CThing* item);                    // 0x00A01B90
};


class CAIBrain
{ public:
    unsigned char _pad[0x18];
    CThing* Creature;                               // +0x18
};


template <class T> class CIntelligentPointer;
template <> class CIntelligentPointer<CThingPlayerCreature> : public CBaseIntelligentPointer { public:   // CIntelligentPointer<CThingPlayerCreature> (Ego_r member type)
    CIntelligentPointer(CThingPlayerCreature* item);    // 0x0048BD00
    CIntelligentPointer& operator=(const CIntelligentPointer& other);   // 0x0048BD20
};

class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

struct CThingWithTCs
{
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                 // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                     // +0x44
    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    FABLE_FORCEINLINE CInterfaceMap::value_type* FindEntry(long type)
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        CInterfaceMap::value_type* it = map->LowerBound(key);
        CInterfaceMap::value_type* end = map->end();
        CInterfaceMap::value_type* sel;
        if (it == end)
            sel = end;
        else if (it->first <= type)
            sel = it;
        else
            sel = end;
        return sel;
    }
};

class CTCBoss
{ public:
    bool IsOnFinalPhase();                          // 0x007AEDE0
    bool IsReadyForPhaseChange() const;                   // 0x007AEE90
};

#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_SPEECH
#include "engine/CAIStateGroupBase.h"
struct CAIStateGroup_BanditKingThrowWeapons : public CAIStateGroupBase
{
    CIntelligentPointer<CThingPlayerCreature> PTargetThing;       // +0x14
    protected:
    virtual bool IsRunnable();
    public:
};

bool CAIStateGroup_BanditKingThrowWeapons::IsRunnable()
{
    CThingPlayerCreature* hero = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
    if (hero && !(hero->m_flags91 & 1))
    {
        CThingWithTCs* creature = (CThingWithTCs*)PBrain->Creature;
        if (creature->HasTC(0xad))
        {
            CTCBoss* boss = (CTCBoss*)creature->FindEntry(0xad)->second;
            if (!boss->IsOnFinalPhase() && boss->IsReadyForPhaseChange())
            {
                const C3DVector& from = PBrain->Creature->GetPos();
                const C3DVector& to = hero->GetPos();
                float dx = to.X - from.X;
                float dy = to.Y - from.Y;
                float dist2 = dx * dx;
                dist2 += dy * dy;
                if (dist2 > 25.0f)
                {
                    CIntelligentPointer<CThingPlayerCreature> target(hero);
                    PTargetThing = target;
                    return true;
                }
            }
        }
    }
    return false;
}
