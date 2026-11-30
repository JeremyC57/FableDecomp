// CGenericVar::Init(const long&) -- store the value in ValSLONG (+0xC) and tag the variant GENERIC_VAR_SLONG
// Leaf: ?Init@CGenericVar@@UAEXABJ@Z
// Name (NF532, 2026-11-30; NF529-2, F529-7): slot 4 of CGenericVar's vftable 0x0129C3E4 (rtti-vtables-full.tsv; NF529 I1's slot reader on the
//   header-built emitter 0x009EA230 reads ??_7CGenericVar@@6B@#4 = ?Init@CGenericVar@@UAEXABJ@Z). The overload is proven from the body, not from the slot order: it
//   stores to +0xC, which is ValSLONG in engine/CGenericVar.h (Type +4, ValString +8, ValSLONG +0xC, ValULONG +0x10, ValBool +0x14, ValFloat +0x18;
//   size 0x1C, as the landed 0x009EA150), and writes Type = GENERIC_VAR_SLONG (value 1; +0xC is the long member, which is what tells this overload from the unsigned long one). The name is in a PDB set (Ego_r.pdb / FableWin.pdb). The row-local
//   model (was self ?Init@FableGenericVar_009ea1b0@@QAEXPBX@Z: a stand-in struct storing a dword through a void pointer) moves onto the header under its existing opt-ins FABLE_RETAIL_CGENERICVAR_PASS27 + FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
//   (no header edit), which declares the five virtual Init overloads.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA1B0, thiscall, one stack argument, `ret 4`.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#include "engine/CGenericVar.h"

void CGenericVar::Init(const long& value)
{
    ValSLONG = value;
    Type = GENERIC_VAR_SLONG;
}
