// CDefClassBase::IsParentDef() const -- the base default: a plain def is not a parent def
// Leaf: ?IsParentDef@CDefClassBase@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0042DA70, `xor al,al ; ret` (thiscall, no arguments).
// Identity: CDefClassBase vftable 0x01230BCC slot 16, ??_7CHitLocationsDef@@6B@ slot 16 (landed witness 0x0045264E); FableWin.pdb
//   ?IsParentDef@CDefClassBase@@UBE_NXZ (one PDB).
// Respell (wfn4 F-WN3A-3): was the free stand-in @CDefClassBase_IsParentDef@4 (extern "C" __fastcall); now the member of
//   engine/CDefClassBase.h (FABLE_RETAIL_DEF_CLASS_BASE).
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/CDefClassBase.h"
bool CDefClassBase::IsParentDef() const
{
    return false;
}
