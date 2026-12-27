// CMaterialDef::Alloc() -- the def factory: new CMaterialDef (operator new 0x00BFEA1A, 0x98 bytes), then a tail jump to the out-of-line default constructor 0x00455CD1 when the block is not null
// Leaf: ?Alloc@CMaterialDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045C2CA, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CMaterialDef@@SIPAVCDefClassBase@@XZ;
//   push 0x98 = sizeof(CMaterialDef) (header assert). Shape: `return new CMaterialDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CMaterialDef::CMaterialDef() 0x00455CD1 (??0CMaterialDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
// R1 (owner 2026-12-06): both PDBs flag the default constructor as compiler-generated, so the class declares none here; VC7.1 writes it in this unit, as retail's own copy 0x00455CD1, and Alloc jumps to it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_MAP_CTOR_NOINLINE
#define FABLE_RETAIL_STLP_TREE_CTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_CMATERIALDEF_ALLOC
#define FABLE_RETAIL_CMATERIALDEF_RTTI_DECLS
#define FABLE_RETAIL_CMATERIALDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CMATERIALDEF_IMPLICIT_CTOR
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CBlendedParticleEffectSet.h"
#include "engine/CMaterialDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CMaterialDef::Alloc()
{
    return new CMaterialDef;
}
