// CAnimFilterOf2Groups::~CAnimFilterOf2Groups() -- the compiler-generated destructor: Group2 then Group1 destroyed, then the inline ~CAnimFilterBase (its vftable store is the only one)
// Leaf: ??1CAnimFilterOf2Groups@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00739DD0, 27 bytes, thiscall, plain `ret`.
// Identity: called as the member destructor of the `CAnimFilterOf2Groups Filter` member (Ego_r.pdb CModeCrouch +0x20, CModeSitChair +0x2C)
//   by the destructors 0x0073FE70 / 0x0073FF40 / 0x00938180 / 0x00938250; the two CCharString members at +4 / +8 and the
//   CAnimFilterBase vftable 0x0122FFCC are the scalar deleting destructor 0x0073EA40's inline copy of the same body; FableWin.pdb
//   ??1CAnimFilterOf2Groups@@UAE@XZ (one PDB). wfb1 (2026-12-01): was a free stand-in Dest_val(PairSlot*) that typed the vftable in.
// Callees: CCharString::~CCharString() 0x0099EAE0 twice; ??_7CAnimFilterBase@@6B@ (the inline ~CAnimFilterBase's store).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // the base ??_G this TU emits is retail's size-optimised copy 0x0041CCE4 (pk EQ; without it NEQ 31 v 29)
#include "fable_string.h"
#include "engine/CAnimFilterOf2Groups.h"

// Emission harness (not a retail function): the class declares no destructor; a qualified call makes VC7.1 emit the implicit
// destructor's COMDAT, as the member destruction in the mode destructors does in retail.
void DestroyCAnimFilterOf2Groups(CAnimFilterOf2Groups* filter)
{
    filter->CAnimFilterOf2Groups::~CAnimFilterOf2Groups();
}
