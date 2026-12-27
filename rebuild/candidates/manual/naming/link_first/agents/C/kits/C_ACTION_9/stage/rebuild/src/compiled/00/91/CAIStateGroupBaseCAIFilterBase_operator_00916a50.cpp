// bool CAIStateGroupBase::CAIFilterBase::operator()() const -- the filter that accepts everything: returns true.
// Leaf: ??RCAIFilterBase@CAIStateGroupBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00916A50, 3 bytes, thiscall; slot 0 of the class table 0x0128FD20. Name and signature: Ego_r.pdb 0x00532860 (its copy in thing_manager.obj) and FableWin.pdb 0x028941B0.
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#include "fable_compiler.h"
#include "engine/CThing.h"
#include "engine/CAIStateGroupBase.h"

bool CAIStateGroupBase::CAIFilterBase::operator()() const
{
    return true;
}
