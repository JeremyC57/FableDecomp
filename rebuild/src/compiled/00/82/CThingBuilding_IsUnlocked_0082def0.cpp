// CThingBuilding::IsUnlocked() const -- a building with a door-list component is unlocked when none of its live door things (those carrying the door component) is locked, barred or shut; a building without the component is never unlocked
// Leaf: IsUnlocked
// Retail: Fable.exe (TLC, VC7.1) @ 0x0082DEF0, 193 bytes (+15 int3). `ret`, bool in al.
// Callees: CVectorMap::LowerBound(const long*) const 0x004365B0 (the building's own 0x21 lookup, const), CBaseIntelligentPointer::
//          GetPItem() const 0x00A01B50 (x3 per door: null test, Dead test, presence test), CVectorMap::LowerBound(const long*)
//          0x0040F020 (the door's 0x26 lookup).
// Shape: the 0x21 bit is word +0x24 bit 1, the 0x26 bit word +0x24 bit 6; the STLport list is walked from the header's next
//        node to the header, each node's intelligent pointer at +8 re-fetched for every test; the three door bytes are tested
//        in the order locked, barred, open.
// Layout: CThing presence bits +0x20, Components +0x44, Dead +0x91 bit 0; the door-list component keeps its list at +0x0C;
//         CTCDoor bytes +0x10 (open), +0x12 (locked), +0x13 (barred) (descriptive).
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
// Same-TU body of the CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound instantiation (a template member, compiled in the
// caller's TU): binary search for the first entry whose type is not below the key read through the pointer.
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
#pragma auto_inline(on)
#pragma auto_inline(off)
// Same-TU body of the CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound instantiation (a template member, compiled in the
// caller's TU): binary search for the first entry whose type is not below the key read through the pointer.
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
struct CIntelligentPointer {                         // CIntelligentPointer<CThing>
    unsigned char _pad00[8];
};
struct SDoorNode {                                   // STLport list node
    SDoorNode*          _M_next;
    SDoorNode*          _M_prev;
    CIntelligentPointer _M_data;                     // +0x08
};
class CTCDoor { public:                                     // interface type 0x26
    unsigned char _pad00[0x10];
    bool          Open;                              // +0x10 (descriptive)
    unsigned char _pad11;
    bool          Locked;                            // +0x12 (descriptive)
    bool          Barred;                            // +0x13 (descriptive)
};
struct CTCDoorList {                                 // interface type 0x21 (descriptive)
    unsigned char _pad00[0x0c];
    SDoorNode*    Doors;                             // +0x0c list<CIntelligentPointer<CThing>> header node
};
class CThing { public:
    unsigned char _pad00[0x20];
    unsigned long m_presentBits[9];                  // +0x20
    CInterfaceMap m_interfaces;                      // +0x44
    unsigned char _pad4c[0x91 - 0x4c];
    unsigned char Dead : 1;                          // +0x91 bit 0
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
class CThingBuilding : public CThing { public:
    bool IsUnlocked() const;
};
bool CThingBuilding::IsUnlocked() const
{
    const CTCDoorList* doors;
    if (GetInterface(&doors, 0x21)) {
        for (SDoorNode* node = doors->Doors->_M_next; node != doors->Doors; node = node->_M_next) {
            const CIntelligentPointer& door = node->_M_data;
            if (((CThing*)((CBaseIntelligentPointer*)&door)->GetPItem()) && !((CThing*)((CBaseIntelligentPointer*)&door)->GetPItem())->Dead) {
                CThing* thing = ((CThing*)((CBaseIntelligentPointer*)&door)->GetPItem());
                CTCDoor* tc;
                if (thing->GetInterface(&tc, 0x26)) {
                    if (tc->Locked || tc->Barred || !tc->Open)
                        return false;
                }
            }
        }
        return true;
    }
    return false;
}