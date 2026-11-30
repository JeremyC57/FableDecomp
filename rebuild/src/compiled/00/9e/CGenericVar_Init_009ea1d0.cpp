// CGenericVar::Init(const unsigned long&) -- store the value in ValULONG (+0x10) and tag the variant GENERIC_VAR_ULONG
// Leaf: ?Init@CGenericVar@@UAEXABK@Z
// Name (NF532, 2026-11-30; NF529-2, F529-7): slot 3 of CGenericVar's vftable 0x0129C3E4 (rtti-vtables-full.tsv; NF529 I1's slot reader on the
//   header-built emitter 0x009EA230 reads ??_7CGenericVar@@6B@#3 = ?Init@CGenericVar@@UAEXABK@Z). The overload is proven from the body, not from the slot order: it
//   stores to +0x10, which is ValULONG in engine/CGenericVar.h (Type +4, ValString +8, ValSLONG +0xC, ValULONG +0x10, ValBool +0x14, ValFloat +0x18;
//   size 0x1C, as the landed 0x009EA150), and writes Type = GENERIC_VAR_ULONG (value 2; +0x10 is the unsigned long member, which is what tells this overload from the long one). The name is in a PDB set (Ego_r.pdb / FableWin.pdb). The row-local
//   model (was self ?Init@FableGenericVar_009ea1d0@@QAEXPBX@Z: a stand-in struct storing a dword through a void pointer) moves onto the header under its existing opt-ins FABLE_RETAIL_CGENERICVAR_PASS27 + FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
//   (no header edit), which declares the five virtual Init overloads.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA1D0, thiscall, one stack argument, `ret 4`.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#include "engine/CGenericVar.h"

void CGenericVar::Init(const unsigned long& value)
{
    ValULONG = value;
    Type = GENERIC_VAR_ULONG;
}
