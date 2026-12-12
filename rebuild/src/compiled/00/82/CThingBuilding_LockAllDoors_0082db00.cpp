// CThingBuilding::LockAllDoors(bool lock, bool checkBlocking) -- walks the building's door list and opens or closes
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// (locks) every live door thing whose door component is lockable by its owner; a door the main player is standing near is
// left alone (unless the player is inside this building), and a closing door that would block the player stays open
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082DB00, `ret 8`.
// Layout: CThing presence bits +0x20, Components +0x44, Dead +0x91 bit 0; door-list component keeps its list at +0x0C;
//         CTCDoor +0x0C owner-lock word (descriptive).
#include "fable_compiler.h"
class CTCBase;
// agentNF15: the stand-in CInterfaceMap struct is the explicit specialisation of CVectorMap<ETCInterfaceType, CTCBase*> (the landed
//   0x0074EE90 idiom); 0x0040F020 is its LowerBound (NF14 / established spelling).
enum ETCInterfaceType { };
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class C> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> value_type;
    value_type* _M_start;                                   // +0x00 (the STLport vector)
    value_type* _M_finish;                                  // +0x04
    const value_type* LowerBound(const ETCInterfaceType& key) const;   // 0x004365B0
    value_type* LowerBound(const ETCInterfaceType& key);    // 0x0040F020
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;
#pragma auto_inline(off)
// inline + noinline: this TU's copy is pick-any (COMDAT selection 2), as the owners 0x0040F020 / 0x004365B0 and every other landed copy emit it (was a strong selection-1 copy).
inline __declspec(noinline) const CInterfaceMap::value_type* CInterfaceMap::LowerBound(const ETCInterfaceType& key) const
{
    const value_type* it = _M_start;
    long count = _M_finish - _M_start;
    while (count > 0) {
        long half = count / 2;
        if (it[half].first < key) {
            it += half + 1;
            count -= half + 1;
        } else
            count = half;
    }
    return it;
}
inline __declspec(noinline) CInterfaceMap::value_type* CInterfaceMap::LowerBound(const ETCInterfaceType& key)
{
    value_type* it = _M_start;
    long count = _M_finish - _M_start;
    while (count > 0) {
        long half = count / 2;
        if (it[half].first < key) {
            it += half + 1;
            count -= half + 1;
        } else
            count = half;
    }
    return it;
}
#pragma auto_inline(on)
class CThing;
class CBaseObject;
class CBaseIntelligentPointer { public:
    CBaseObject* GetPItem() const;   // 0x00A01B50 (Ego_r.pdb ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ)
};
struct CIntelligentPointer {
    unsigned char _pad00[8];
};
struct SDoorNode {
    SDoorNode*          _M_next;
    SDoorNode*          _M_prev;
    CIntelligentPointer _M_data;                     // +0x08
};
class CTCDoor { public:                                     // interface type 0x26
    unsigned char _pad00[0x0c];
    long          OwnerLock;                         // +0x0c (descriptive)
    bool IsLockableByOwner() const;                        // 0x00730610
    bool IsClosed();                                 // 0x0082CF40
    void ScriptTriggerOpen(bool open);               // 0x007305D0
};
struct CTCDoorList {                                 // interface type 0x21
    unsigned char _pad00[0x0c];
    SDoorNode*    Doors;                             // +0x0c
};
struct CTCCurrentBuilding {                          // interface type 0x75 (descriptive)
    unsigned char _pad00[0x0c];
    CIntelligentPointer Building;                    // +0x0c
};
#include "engine/C3DVector.h"
class CTCSwitchableNavigation { public:                     // interface type 0x79
    bool WouldBlockPos(const C3DVector& pos);        // 0x00787620
};
class CPlayer;
class CThingCreatureBase;
// CPlayerManager: the shared model engine/CPlayerManager.h (Ego_r.pdb CPlayerManager; the five accessors declared
//   there with their retail addresses: GetPlayer 0x004498C0 / 0x00449910, GetMainPlayer 0x00449970 / 0x00449960,
//   GetMainPlayerNumber 0x00449700).
#include "engine/CPlayerManager.h"
class CThingPlayerCreature;
class CPlayer { public:
    const CThingPlayerCreature* PeekPControlledCreature() const;   // 0x00487DD0
    CThingPlayerCreature* GetPControlledCreature() const;         // 0x00487DC0
};
class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                  // +0x20
    CInterfaceMap m_interfaces;                      // +0x44
    unsigned char _pad4c[0x91 - 0x4c];
    unsigned char Dead : 1;                          // +0x91 bit 0
protected:                                           // Ego_r.pdb CThing protected accessors
    const CPlayerManager& PeekPlayerManager() const; // 0x004C79F0
    CPlayerManager& GetPlayerManager();              // 0x004C7A00
public:
    const C3DVector& GetPos() const;            // 0x004C73D0
    template<class T> FABLE_FORCEINLINE bool GetInterface(T** out, long wanted)
    {
        if (m_presentBits[wanted >> 5] & (1UL << (wanted & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)wanted;
            CInterfaceMap* map = &m_interfaces;
            CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->_M_finish || wanted < it->first)
                it = map->_M_finish;
            *out = (T*)it->second;
            return true;
        }
        return false;
    }
    template<class T> FABLE_FORCEINLINE bool GetInterface(const T** out, long wanted) const
    {
        if (m_presentBits[wanted >> 5] & (1UL << (wanted & 31))) {
            ETCInterfaceType type = (ETCInterfaceType)wanted;
            const CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::value_type* it = map->LowerBound(type);
            if (it == map->_M_finish || wanted < it->first)
                it = map->_M_finish;
            *out = (const T*)it->second;
            return true;
        }
        return false;
    }
};
class CThingCreatureBase : public CThing { public:};
class CThingPlayerCreature : public CThingCreatureBase { };
extern const float G_DoorPlayerRadiusSq;             // 0x0125D108
class CThingBuilding : public CThing { public:
    void LockAllDoors(bool lock, bool checkBlocking);
};
void CThingBuilding::LockAllDoors(bool lock, bool checkBlocking)
{
    CTCDoorList* doors;
    if (GetInterface(&doors, 0x21)) {
        for (SDoorNode* node = doors->Doors->_M_next; node != doors->Doors; node = node->_M_next) {
            const CIntelligentPointer& door = node->_M_data;
            CTCDoor* tc;
            if (((CThing*)((CBaseIntelligentPointer*)&door)->GetPItem()) && !((CThing*)((CBaseIntelligentPointer*)&door)->GetPItem())->Dead && ((CThing*)((CBaseIntelligentPointer*)&door)->GetPItem()) && !((CThing*)((CBaseIntelligentPointer*)&door)->GetPItem())->Dead
                && ((CThing*)((CBaseIntelligentPointer*)&door)->GetPItem())->GetInterface(&tc, 0x26)) {
                if (!tc->IsLockableByOwner())
                    continue;
                const CThingCreatureBase* hero = static_cast<const CThingBuilding*>(this)->PeekPlayerManager().GetMainPlayer().PeekPControlledCreature();
                if (hero && !hero->Dead && lock && tc->OwnerLock) {
                    const C3DVector& a = ((CThing*)((CBaseIntelligentPointer*)&door)->GetPItem())->GetPos();
                    const C3DVector& b = hero->GetPos();
                    float dx = b.X - a.X;
                    float dy = b.Y - a.Y;
                    float dz = b.Z - a.Z;
                    if (dz * dz + dy * dy + dx * dx < G_DoorPlayerRadiusSq)
                        continue;
                    const CTCCurrentBuilding* current;
                    if (hero->GetInterface(&current, 0x75) && ((CThing*)((CBaseIntelligentPointer*)&(current->Building))->GetPItem()) == this)
                        continue;
                    tc->OwnerLock = 0;
                }
                if (!tc->IsClosed() && lock && checkBlocking) {
                    CThingCreatureBase* player = GetPlayerManager().GetMainPlayer().GetPControlledCreature();
                    CTCSwitchableNavigation* nav;
                    if (((CThing*)((CBaseIntelligentPointer*)&door)->GetPItem())->GetInterface(&nav, 0x79) && nav->WouldBlockPos(player->GetPos()))
                        continue;
                }
                tc->ScriptTriggerOpen(!lock);
            }
        }
    }
}