// CTavernGameCardBaseDef::Alloc() -- the def factory: new CTavernGameCardBaseDef (operator new 0x00BFEA1A, 0x84 bytes), then a tail jump to the out-of-line default constructor 0x004E1195 when the block is not null
// Leaf: ?Alloc@CTavernGameCardBaseDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E2DB2, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CTavernGameCardBaseDef@@SIPAVCDefClassBase@@XZ;
//   push 0x84 = sizeof(CTavernGameCardBaseDef) (header assert). Shape: `return new CTavernGameCardBaseDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CTavernGameCardBaseDef::CTavernGameCardBaseDef() 0x004E1195. Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
// R1 (owner 2026-12-06): both PDBs flag the default constructor as compiler-generated, so the class declares none here; VC7.1 writes it in this unit, as retail's own copy 0x004E1195, and Alloc jumps to it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_CARDORDERS
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_CARDPACK
#define FABLE_RETAIL_CTAVERNGAMECARDBASEDEF_IMPLICIT_CTOR
#include "fable_string.h"
#include "engine/CCardPositionsDef.h"
#include "engine/CCardDef.h"
#include "engine/CTavernGameCardBaseDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CTavernGameCardBaseDef::Alloc()
{
    return new CTavernGameCardBaseDef;
}
