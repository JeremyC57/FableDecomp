// NEntityEvents::CEventReceivedItem::~CEventReceivedItem() -- this class's vtable; when the event owns the item (+0x18) and the item at +0x10 is live and not flagged (bit 0 of +0x91), kill it; then the two intelligent pointers at +0x10 / +8 destroyed out of line and the CEventBase vtable
// Leaf: ??1CEventReceivedItem@NEntityEvents@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00810FE0, length 88 bytes.
// Callees: CBaseIntelligentPointer::GetPItem @ 0x00A01B50 (three times, on +0x10: out of line each time), CThing::Kill @ 0x004C9B80 (on the item, 0),
// CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 twice. Vtables 0x01272360 = NEntityEvents::CEventReceivedItem, 0x0124F2C4 = CEventBase (rtti-vtables.tsv).
// Shape: the ownership byte through al before the vtable store's `je`, the pointer address kept in edi across the three accessor calls; members destroyed in
// reverse order, the inlined base destructor last.
#include "engine/CThing.h"
struct CThing_00810fe0 {
    unsigned char _pad[0x91];
    unsigned char m_flags;                         // +0x91
};

// Naming (NF480 gen, 2026-11-28): callee-only rebind of this row's calls to their PDB spellings (T1 tracker; the target
//   self rows' Leaf / both PDB name sets), through a bodiless declaration or the row's own model (no layout; rulings r2/r3, NF438 q1 friend):
//   0x00A01B50 ?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ (was ?GetPItem@CBaseIntelligentPointer@@QAEPAUCThing_00810fe0@@XZ)
class CBaseObject;
struct CBaseIntelligentPointer {                   // 8 bytes: vptr + the pointee link
    virtual void v00();
    void* m_pItem;                                 // +0x04
    CBaseObject* GetPItem() const;                      // 0x00A01B50
    virtual ~CBaseIntelligentPointer();                    // 0x00A01C10
};

struct CIntelligentPointer : CBaseIntelligentPointer {   // vtable 0x01238C6C
    virtual void v00();
};

namespace NEntityEvents {
class CEventBase { public:                                // vtable 0x0124F2C4
    virtual void v00();
    long m_eventType;                              // +0x04
    ~CEventBase() { }
};

class CEventReceivedItem : public CEventBase { public:                      // vtable 0x01272360
    CIntelligentPointer m_giver;                   // +0x08
    CIntelligentPointer m_item;                    // +0x10
    bool                m_ownsItem;                // +0x18
    virtual void v00();
    ~CEventReceivedItem();
};
}

NEntityEvents::CEventReceivedItem::~CEventReceivedItem()
{
    if (m_ownsItem) {
        if (reinterpret_cast<CThing_00810fe0*>(m_item.GetPItem())) {
            if (!(reinterpret_cast<CThing_00810fe0*>(m_item.GetPItem())->m_flags & 1))
                ((CThing*)(reinterpret_cast<CThing_00810fe0*>(m_item.GetPItem())))->Kill(0);
        }
    }
}