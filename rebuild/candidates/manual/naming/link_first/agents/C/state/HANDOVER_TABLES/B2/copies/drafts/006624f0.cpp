// CThingCreatureBase::SetAttackedByCreature(CThingCreatureBase* attacker) -- record the attacker and the world frame of the attack
// Retail: Fable.exe (TLC, VC7.1) @ 0x006624F0, 85 bytes (+ int3 padding).
// Callees: static CWorld::GetWorldFrame @ 0x0049D870, CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10,
//          SetPItem @ 0x00A01B90 (on the temporary, then on PLastAttackedByCreature), GetPItem @ 0x00A01B50,
//          ~CBaseIntelligentPointer @ 0x00A01C10. Vtable 0x0123E7D8: CIntelligentPointer<CThingCreatureBase> (the
//          inlined derived constructor's store).
// Layout: PLastAttackedByCreature at retail +0xf4, WFLastAttackedByCreature at +0xfc (PDB +0x110/+0x118).
// Shape: the landed SetPTarget family (0x007A7150, there <CThing>): here an 8-byte stack CIntelligentPointer<CThingCreatureBase> built by the inline
//   default constructor, pointed at the argument, read back into the member pointer and destroyed. The frame
//   store comes first (no GetWorld call here: the static getter is called directly).
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
class CBaseObject;
class CThingCreatureBase;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"

class CWorld { public:
    static long __fastcall GetFrame();                    // 0x0049D870
};

class CThingCreatureBase { public:
    unsigned char _pad000[0xf4];
    CBaseIntelligentPointer PLastAttackedByCreature;    // +0xf4
    unsigned long WFLastAttackedByCreature;             // +0xfc
    void SetAttackedByCreature(CThingCreatureBase* attacker);
};

void CThingCreatureBase::SetAttackedByCreature(CThingCreatureBase* attacker)
{
    WFLastAttackedByCreature = CWorld::GetFrame();
    CIntelligentPointer<CThingCreatureBase> pointer;
    pointer.SetPItem((CBaseObject*)attacker);
    PLastAttackedByCreature.SetPItem(pointer.GetPItem());
}