// CTCCarryable::GetPCarriedByThing() -- the thing that carries this one, 0 when none does
// Leaf: ?GetPCarriedByThing@CTCCarryable@@QAEPAVCThing@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00705180; the const twin 0x00705170 stands before it (engine/CTCCarryable.h names both).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCCARRYABLE_NONCONST_CARRIER
#include "engine/CTCCarryable.h"
#include "engine/CTCCarrying.h"

CThing* CTCCarryable::GetPCarriedByThing()
{
    return PCarryingTC ? PCarryingTC->ParentThing : 0;
}
