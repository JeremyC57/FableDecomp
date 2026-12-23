// Leaf: ?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ
// CScriptThing::MsgWhoKnockedMeOut() -- return who knocked the thing out: a copy of the (null) handle itself when it has no implementation, else the implementation's answer
// Retail: Fable.exe (TLC, VC7.1) @ 0x004ABF80, 60 bytes (vtable 0x01238C8C slot 33, `?MsgWhoKnockedMeOut@CScriptThing@@UBE?AV1@XZ`).
// Callees: the implementation's own MsgWhoKnockedMeOut (virtual slot 33 = +0x84); the copy
// constructor 0x004ABE90 is inlined here (vtable store, two word copies, `inc` of the count block).
//
// Shape: a CScriptThing returned by value through the hidden pointer. The pimpl handle forwards every
// virtual to the SAME virtual of the CScriptThing held in PImp.Data; with no implementation it returns
// `*this` (a null handle). Twins at 0x004ABEC0/0x004ABF00/0x004ABF40 differ only in the slot; the
// first of the family (MsgWhoKilledMe 0x004ABE60) calls the copy constructor out of line because the
// inline definition follows it in the retail TU.
// Model: CScriptThing (PDB: 0xc bytes) = CBase (vptr; virtual destructor 0x0099A2E0) +
// CCountedPointer<CScriptThing> PImp {Data +4, Info +8}; slots 1..32 hold their place (names in the
// comments from rtti-vtables.tsv / the landed CScriptThing bodies). The engine header flattens the vptr
// and cannot carry the virtual table, so the class is modelled locally with the header's member names.
// The implementation pointer is read into a local: retail keeps it in eax for the vtable fetch and
// `mov ecx,eax` (re-reading the member reloads `[ecx+4]` into ecx).

class CCPPointerInfo { public:
    long m_references;                       // +0 reference count
};

struct CBase {
    virtual ~CBase();                        // 0x0099A2E0
};

class CScriptThing;

struct CCountedPointer_CScriptThing {
    CScriptThing* Data;                      // +0
    CCPPointerInfo* Info;                    // +4
    CCountedPointer_CScriptThing(const CCountedPointer_CScriptThing& other)
        : Data(other.Data), Info(other.Info)
    {
        if (Info)
            ++Info->m_references;
    }
};

#include "engine/fable_slot_types.h"
class CScriptThing : public CBase { public:
    CCountedPointer_CScriptThing PImp;       // +0x04
    CScriptThing(const CScriptThing& other) : PImp(other.PImp) {}   // 0x004ABE90 (inlined)
    virtual ~CScriptThing();                 // slot 0
    
#define FABLE_SLOT_FIRST 1
#define FABLE_SLOT_LAST 78
#include "engine/CScriptThingSlots.h"
  // GetName
  // SetDataString
  // GetPos
  // GetCurrentMapName
      // GetHomeMapName
      // GetAngleXY
      // GetPThing
      // GetPThingUniqueID
      // GetCurrentStateGroupType
      // GetCurrentScriptPriority
      // IsSneaking
      // IsAwareOfHero
      // MsgIsTriggeredBy
      // MsgIsKilledBy
      // MsgWhoKilledMe
      // MsgIsUsedBy
      // MsgIsHitBy
      // MsgIsHitByWithFlourish
      // MsgIsHitByWithDecapitate
      // MsgIsHitByWithWeapon
      // MsgIsHitByWithProjectileWeapon
      // MsgWhoHitMe
      // MsgIsTalkedToBy
      // MsgWhoTalkedToMe
      // MsgExpressionPerformedTo
      // MsgWhoExpressedToMe
      // MsgHowLongWasExpressionPerformed
      // MsgIsKnockedOutBy
};

CScriptThing CScriptThing::MsgWhoKnockedMeOut() const
{
    CScriptThing* implementation = PImp.Data;
    if (implementation == 0)
        return *this;
    return implementation->MsgWhoKnockedMeOut();
}