// CTargetingDef::Alloc() -- the def factory: new CTargetingDef (operator new 0x00BFEA1A, 0x90 bytes), then a tail jump to the out-of-line default constructor 0x004538CB when the block is not null
// Leaf: ?Alloc@CTargetingDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004546F5, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CTargetingDef@@SIPAVCDefClassBase@@XZ;
//   push 0x90 = sizeof(CTargetingDef) (header assert). Shape: `return new CTargetingDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CTargetingDef::CTargetingDef() 0x004538CB (??0CTargetingDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
// R1 (owner 2026-12-06): both PDBs flag the default constructor as compiler-generated, so the class declares none here; VC7.1 writes it in this unit, as retail's own copy 0x004538CB, and Alloc jumps to it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CTARGETINGDEF_ALLOC
#define FABLE_RETAIL_CTARGETINGDEF_RTTI_DECLS
#define FABLE_RETAIL_CTARGETINGDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CTARGETINGDEF_IMPLICIT_CTOR
#include "fable_string.h"
#include "engine/ETargetingType.h"
#include "engine/CTargetingDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CTargetingDef::Alloc()
{
    return new CTargetingDef;
}
