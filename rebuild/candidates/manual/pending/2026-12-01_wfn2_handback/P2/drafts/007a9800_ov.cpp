// CTCBattleCharge's scalar deleting destructor (free __fastcall stand-in) -- run ~CTCBattleCharge, free the object when bit 0 of flags is set, return it
// Leaf: ?CTCBattleCharge_scalar_deleting_destructor@@YIPAXPAVCTCBattleCharge@@HI@Z
// WN2B overlay probe (header lane): engine/CTCBattleCharge.h with the proposed FABLE_RETAIL_CTCBATTLECHARGE_DTOR declaration; the
//   destructor is called directly (qualified), binding ??1CTCBattleCharge@@UAE@XZ 0x007A73F0.
#define FABLE_RETAIL_CTCBATTLECHARGE_DTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "fable_string.h"
#include "engine/CTCBattleCharge.h"
void operator delete(void*);

void* __fastcall CTCBattleCharge_scalar_deleting_destructor(CTCBattleCharge* charge, int edx_unused, unsigned int flags)
{
    charge->CTCBattleCharge::~CTCBattleCharge();
    if (flags & 1)
        operator delete(charge);
    return charge;
}
