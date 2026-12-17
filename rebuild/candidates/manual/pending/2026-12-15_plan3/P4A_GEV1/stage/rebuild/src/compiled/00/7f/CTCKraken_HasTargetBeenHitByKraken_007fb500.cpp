// CTCKraken::HasTargetBeenHitByKraken() -- drop dead tentacle pointers from the list, then ask the live target's entity-events component whether one of the live tentacles has hit it
// Leaf: ?HasTargetBeenHitByKraken@CTCKraken@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FB500, length 262 bytes (+ int3 padding), bool in al. FableWin.pdb
// ?HasTargetBeenHitByKraken@CTCKraken@@QAE_NXZ.
// Callees: CBaseIntelligentPointer ctor @ 0x00A01B10 / SetPItem @ 0x00A01B90 / GetPItem @ 0x00A01B50 / ~ @ 0x00A01C10
// (CIntelligentPointer<CThing> vtable 0x01238C6C), list<CIntelligentPointer<CThing> >::remove(const value&) @ 0x0065DE8A
// (catalog "CEditControlCentre::SetScriptBrushThingsToMove" is propagated), the const component-map LowerBound @ 0x004365B0,
// CTCEntityEvents::GetEvent<NEntityEvents::CEventHitBy, NEntityEvents::CIsHitEventHitBy>(CEventHitBy**, const
// CIsHitEventHitBy&) @ 0x007FCE10.
// Shape: the null intelligent-pointer temporary built for remove() and destroyed straight after (direct base dtor call);
// STLport list::size() as a counting walk (`> 0`, unsigned); IS_THING_ALIVE on the target is the landed double-GetPItem
// helper, then a third GetPItem result feeds HasTC(0x42) (UsingComponents[2] bit 2) and the const map lookup; the tentacle
// walk re-reads end() every pass; the hit predicate holds the tentacle and sits in the lookup key's frame word, the event
// out-pointer in the dead temporary's word.
// Layout: Ego_r.pdb CTCKraken: PTarget +0x20 (CIntelligentPointer<CThing>), Tentacles +0x30 (STLport list: one node
// pointer). No engine header.
#include "fable_compiler.h"
class CBaseObject;
class CThing;
struct CBaseIntelligentPointer {                // 8 bytes: vptr + the pointed-to item
    CBaseObject* m_pItem;                       // +4 (after the vptr)
    CBaseIntelligentPointer();                  // 0x00A01B10
    virtual ~CBaseIntelligentPointer();         // 0x00A01C10
    CBaseObject* GetPItem() const;                   // 0x00A01B50
    void SetPItem(CBaseObject* item);           // 0x00A01B90
};
template <class T> class CIntelligentPointer : public CBaseIntelligentPointer {   // CIntelligentPointer<CThing>: vtable 0x01238C6C
public:
    CIntelligentPointer(T* item) : CBaseIntelligentPointer() { SetPItem((CBaseObject*)item); }
};
struct CTCBase_Retail;
class CTCBase;
enum ETCInterfaceType { };                                   // CTCBase interface type (values unused here)
namespace std { template <class T1, class T2> struct pair { T1 first; T2 second; }; }   // STLport 4.6 <utility>
template <class K, class V> class CKeyPairCompareLess;
template <class K, class V, class TCompare> class CVectorMap;
typedef std::pair<ETCInterfaceType, CTCBase*> STCEntry_Retail;
template <> class CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > { public:
    STCEntry_Retail* m_pFirst;
    STCEntry_Retail* m_pLast;
    STCEntry_Retail* m_pEnd;
    const STCEntry_Retail* LowerBound(const ETCInterfaceType& kind) const;   // 0x004365B0
    FABLE_FORCEINLINE CTCBase_Retail* Find(long kind) const
    {
        const STCEntry_Retail* it = LowerBound((ETCInterfaceType)kind);
        return ((CTCBase_Retail*)((it == m_pLast || kind < it->first) ? m_pLast : it)->second);
    }
};
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CTCMap_Retail;
class CThing { public:
    unsigned char  _pad00[0x20];
    unsigned long  m_tcMask[8];                 // +0x20 UsingComponents
    unsigned char  _pad40[4];
    CTCMap_Retail  m_tcs;                       // +0x44
    unsigned char  _pad50[0x41];
    unsigned char  m_flags91;                   // +0x91 bit 0: dead
    FABLE_FORCEINLINE unsigned long HasTC(long kind) const { return m_tcMask[kind >> 5] & (1UL << (kind & 31)); }
};
inline bool IS_THING_ALIVE(const CBaseIntelligentPointer& p)
{
    if (((CThing*)p.GetPItem()) != 0) {
        if (!(((CThing*)p.GetPItem())->m_flags91 & 1))
            return true;
    }
    return false;
}
namespace NEntityEvents {
class CEventHitBy;
class CIsHitEventHitBy { public:
    CThing* HitBy;
    CIsHitEventHitBy(CThing* thing) : HitBy(thing) { }
};
}
class CTCEntityEvents { public:
    // P4A round 23 (GetEvent unit): the const member template Ego_r.pdb / FableWin.pdb ??$GetEvent@..@CTCEntityEvents@@QBE_N..@Z,
    // was a non-template overload; the call deduces the instance: 0x007FCE10 GetEvent<CEventHitBy, CIsHitEventHitBy>.
    template <class TEvent, class TFilter> bool GetEvent(TEvent** out, const TFilter& filter) const;
};
struct SThingListNode {                         // STLport _List_node<CIntelligentPointer<CThing> >
    SThingListNode* _M_next;
    SThingListNode* _M_prev;
    CIntelligentPointer<CThing> _M_data;                // +0x08
};
namespace std {
template <class _Tp> class allocator;
template <class _Tp, class _Alloc = allocator<_Tp> > class list {   // STLport 4.6 list<CIntelligentPointer<CThing> > (the node pointer only)
public:
    SThingListNode* _M_node;
    unsigned long size() const
    {
        unsigned long n = 0;
        for (SThingListNode* p = _M_node->_M_next; p != _M_node; p = p->_M_next)
            ++n;
        return n;
    }
    void remove(const _Tp& value);              // 0x0065DE8A (FableWin ?remove@?$list@V?$CIntelligentPointer@VCThing@@@@..@std@@QAEXABV?$CIntelligentPointer@VCThing@@@@@Z)
};
}

class CTCKraken { public:
    void*   __vftable;                          // +0x00
    CThing* ParentThing;                        // +0x04 (CTCBase)
    unsigned char _pad08[0x20 - 0x08];
    CBaseIntelligentPointer PTarget;            // +0x20
    unsigned char _pad28[0x30 - 0x28];
    std::list<CIntelligentPointer<CThing> > Tentacles;   // +0x30
    bool HasTargetBeenHitByKraken();
};

bool CTCKraken::HasTargetBeenHitByKraken()
{
    Tentacles.remove(CIntelligentPointer<CThing>(0));
    if (Tentacles.size() > 0 && IS_THING_ALIVE(PTarget)) {
        CThing* target = ((CThing*)PTarget.GetPItem());
        if (target->HasTC(0x42)) {
            CTCEntityEvents* events = (CTCEntityEvents*)target->m_tcs.Find(0x42);
            for (SThingListNode* it = Tentacles._M_node->_M_next; it != Tentacles._M_node; it = it->_M_next) {
                CThing* tentacle = ((CThing*)it->_M_data.GetPItem());
                if (tentacle && !(tentacle->m_flags91 & 1)) {
                    NEntityEvents::CEventHitBy* event;
                    if (events->GetEvent(&event, NEntityEvents::CIsHitEventHitBy(tentacle)))
                        return true;
                }
            }
        }
    }
    return false;
}