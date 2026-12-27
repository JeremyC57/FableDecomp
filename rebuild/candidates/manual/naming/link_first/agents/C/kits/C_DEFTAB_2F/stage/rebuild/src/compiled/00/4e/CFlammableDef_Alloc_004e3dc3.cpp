// CFlammableDef::Alloc() -- the def factory: new CFlammableDef (operator new 0x00BFEA1A, 0x4C bytes), then a tail jump to the out-of-line default constructor 0x004E284B when the block is not null
// Leaf: ?Alloc@CFlammableDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E3DC3, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CFlammableDef@@SIPAVCDefClassBase@@XZ;
//   push 0x4C = sizeof(CFlammableDef) (retail push; the header asserts no size). Shape: `return new CFlammableDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CFlammableDef::CFlammableDef() 0x004E284B (??0CFlammableDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
// R1 (owner 2026-12-06): both PDBs flag the default constructor as compiler-generated, so the class declares none here; VC7.1 writes it in this unit, as retail's own copy 0x004E284B, and Alloc jumps to it.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING_COMPARE_FRIEND
#define FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR_DECL
#define FABLE_RETAIL_CFIREEFFECTCREATIONSET_DTOR_DECL
#define FABLE_RETAIL_CINITBASECLASS_VALIDATE
#define FABLE_RETAIL_FLAMMABLE_INIT_FIRE_POINTS_PASS29
#define FABLE_RETAIL_CFLAMMABLEDEF_RTTI_DECLS
#define FABLE_RETAIL_CFLAMMABLEDEF_ALLOC
#define FABLE_RETAIL_CFLAMMABLEDEF_DEF_OVERRIDES
#define FABLE_RETAIL_CFLAMMABLEDEF_IMPLICIT_CTOR
#include "fable_string.h"
#include "engine/CFlammableDef.h"
#pragma optimize("s", on)

CDefClassBase* FABLE_FASTCALL CFlammableDef::Alloc()
{
    return new CFlammableDef;
}
