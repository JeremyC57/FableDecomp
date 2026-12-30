// CChestDef::Alloc() -- the definition factory: a new CChestDef
// Leaf: ?Alloc@CChestDef@@SIPAVCDefClassBase@@XZ
// Name: all three PDBs (public static __fastcall). Class: engine/CChestDef.h.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D805C, 22 bytes: operator new(0x3c) 0x00BFEA1A, null-checked, then a jump to the constructor 0x004D3826.
#define FABLE_RETAIL_CCHESTDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHESTDEF_ALLOC
#include "engine/CChestDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CChestDef::Alloc()
{
    return new CChestDef;
}
