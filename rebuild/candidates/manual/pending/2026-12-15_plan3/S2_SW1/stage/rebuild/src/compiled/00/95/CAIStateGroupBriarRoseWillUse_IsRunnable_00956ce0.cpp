// CAIStateGroup_BriarRoseWillUse::IsRunnable() -- once the world frame reaches NextUseFrame, take the creature's live attack target (interface 8, slot 29) as PTargetThing
// Leaf: ?IsRunnable@CAIStateGroup_BriarRoseWillUse@@UAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00956CE0, length 170 bytes (+ int3 padding).
// Callees: CAIStateGroupBase::GetWorld @ 0x008FCFC0, CWorld::GetWorldFrame @ 0x0049D870 (static; manifest
// "GFGetPreMainMemoryUsed" is propagated), CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound @ 0x004365B0 (type 8),
// component slot 29 (+0x74), CBaseIntelligentPointer ctor/SetPItem/GetPItem/dtor @ 0x00A01B10/0x00A01B90/0x00A01B50/0x00A01C10.
// Shape: `GetPWorld()->GetWorldFrame()` keeps the accessor call before the static call; the target's dead bit is tested
// inline; PTargetThing = CIntelligentPointer<CThing>(target) (vtable 0x01238C6C) through SetPItem(GetPItem()).
// Layout: PTargetThing +0x14, next-use frame +0x1c (local model; the header is byte-flattened).
#include "fable_compiler.h"
class CThing;

class CBaseObject;
struct CBaseIntelligentPointer
{
    virtual void v00();
    CThing* m_pItem;                                // +0x04
    CBaseIntelligentPointer();                      // 0x00A01B10
    virtual ~CBaseIntelligentPointer();                     // 0x00A01C10
    CBaseObject* GetPItem() const;                       // 0x00A01B50
    void SetPItem(CBaseObject*a0);                    // 0x00A01B90
};

template <class T>
class CIntelligentPointer : public CBaseIntelligentPointer   // inline ctor stores the template's vtable after the base ctor
{ public:
    virtual void v00();
    FABLE_FORCEINLINE CIntelligentPointer() { }
    FABLE_FORCEINLINE CIntelligentPointer(T* item) { SetPItem((CBaseObject*)((CThing*)item)); }
    T* Get() const { return (T*)GetPItem(); }
};

class CTCBase;

enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    typedef std::pair<ETCInterfaceType, CTCBase*> SEntry;
    SEntry* first;                                  // +0x00
    SEntry* last;                                   // +0x04
    const SEntry* LowerBound(const ETCInterfaceType& type) const;           // 0x004365B0
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CThing
{ public:
    unsigned char _pad0[0x20];
    unsigned long m_presentBits[9];                 // +0x20 std::bitset of interface types
    CInterfaceMap m_interfaces;                     // +0x44
    unsigned char _pad_0x4c[0x91 - 0x4c];
    unsigned char m_flags91;                        // +0x91 bit 0: dead

    FABLE_FORCEINLINE bool HasTC(long type) const
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
            return true;
        return false;
    }
    FABLE_FORCEINLINE const CInterfaceMap::SEntry* FindEntry(long type)    // the entry; `->component` read at the call site
    {
        ETCInterfaceType key = (ETCInterfaceType)(type);
        CInterfaceMap* map = &m_interfaces;
        const CInterfaceMap::SEntry* it = map->LowerBound(key);
        CInterfaceMap::SEntry* end = map->last;
        const CInterfaceMap::SEntry* sel;
        if (it == end)
            sel = end;
        else if (it->first <= type)
            sel = it;
        else
            sel = end;
        return sel;
    }
    template <class T> FABLE_FORCEINLINE bool GetInterface(long type, T** out)
    {
        if (m_presentBits[type >> 5] & (1UL << (type & 31)))
        {
            ETCInterfaceType key = (ETCInterfaceType)(type);
            CInterfaceMap* map = &m_interfaces;
            const CInterfaceMap::SEntry* it = map->LowerBound(key);
            if (it == map->last || type < it->first)
                it = map->last;
            *out = (T*)it->second;
            return true;
        }
        return false;
    }
};

class CAIBrain
{ public:
    unsigned char _pad0[0x18];
    CThing* Creature;                               // +0x18
};

class CWorld;


struct CTCAttackTarget                              // interface type 8 component
{
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual CThing* GetTarget();                    // slot 29 (+0x74)
};

class CWorld
{ public:
    static long __fastcall GetFrame();                    // 0x0049D870
};

class CAIStateGroupBase { public:
    virtual void v00();
    CAIBrain* PBrain;                               // +0x04
    unsigned char _pad08[0x0c];                     // +0x08
protected:
    CWorld& GetWorld() const;   // 0x008FCFC0 (Ego_r.pdb ?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ)
};

struct CAIStateGroup_BriarRoseWillUse : CAIStateGroupBase
{
    CBaseIntelligentPointer PTargetThing;           // +0x14
    long NextUseFrame;                              // +0x1c
    virtual bool IsRunnable();   // virtual: RTTI slot, Ego_r / FableWin `U` (plan 3 kit SW1)
};

bool CAIStateGroup_BriarRoseWillUse::IsRunnable()
{
    if (GetWorld().GetFrame() >= NextUseFrame && PBrain->Creature->HasTC(8))
    {
        CThing* target = ((CTCAttackTarget*)PBrain->Creature->FindEntry(8)->second)->GetTarget();
        if (target && !(target->m_flags91 & 1))
        {
            PTargetThing.SetPItem((CBaseObject*)(((CThing*)CIntelligentPointer<CThing>(target).GetPItem())));
            return true;
        }
    }
    return false;
}