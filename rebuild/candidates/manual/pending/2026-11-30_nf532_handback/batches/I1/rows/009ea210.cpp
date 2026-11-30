// CGenericVar::Init(const CCharString&) -- store the value in ValString (+0x8) and tag the variant GENERIC_VAR_STRING
// Leaf: ?Init@CGenericVar@@UAEXABVCCharString@@@Z
// Name (NF532, 2026-11-30; NF529-2, F529-7): slot 1 of CGenericVar's vftable 0x0129C3E4 (rtti-vtables-full.tsv; NF529 I1's slot reader on the
//   header-built emitter 0x009EA230 reads ??_7CGenericVar@@6B@#1 = ?Init@CGenericVar@@UAEXABVCCharString@@@Z). The overload is proven from the body, not from the slot order: it
//   stores to +0x8, which is ValString in engine/CGenericVar.h (Type +4, ValString +8, ValSLONG +0xC, ValULONG +0x10, ValBool +0x14, ValFloat +0x18;
//   size 0x1C, as the landed 0x009EA150), and writes Type = GENERIC_VAR_STRING (value 5; the copy is CCharString::operator= 0x0099EFB0). The name is in a PDB set (Ego_r.pdb / FableWin.pdb). The row-local
//   model (was self ?Init@CGenericVar@@QAEXABVCCharString@@@Z: a non-virtual Init on a local CGenericVar with a local CCharString) moves onto the header under its existing opt-ins FABLE_RETAIL_CGENERICVAR_PASS27 + FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
//   (no header edit), which declares the five virtual Init overloads.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009EA210, thiscall, one stack argument, `ret 4`.
#define FABLE_RETAIL_CGENERICVAR_PASS27
#define FABLE_RETAIL_PROCESS_COMMAND_LINE_PASS29
#include "engine/CGenericVar.h"

void CGenericVar::Init(const CCharString& value)
{
    ValString = value;
    Type = GENERIC_VAR_STRING;
}
