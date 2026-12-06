// CThingBaseDef::Alloc() -- the def factory: new CThingBaseDef (operator new 0x00BFEA1A, 0x70 bytes), then a tail jump to the out-of-line default constructor 0x006772D0 when the block is not null
// Leaf: ?Alloc@CThingBaseDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0044C0F0, 24 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CThingBaseDef@@SIPAVCDefClassBase@@XZ;
//   push 0x70 = sizeof(CThingBaseDef) (header assert). Shape: `return new CThingBaseDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/O2: `add esp,4`; no size pragma).
// Callees: operator new 0x00BFEA1A; CThingBaseDef::CThingBaseDef() 0x006772D0 (??0CThingBaseDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHINGBASEDEF
#define FABLE_RETAIL_CTHINGBASEDEF_ALLOC
#define FABLE_RETAIL_CTHINGBASEDEF_CTOR_DECL
#define FABLE_RETAIL_CTHINGBASEDEF_HP29_DECLS
#define FABLE_RETAIL_CTHINGCREATUREDEF_TRANSFER_PASS24
#define FABLE_RETAIL_CTHINGBASEDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CThingBaseDef.h"

CDefClassBase* FABLE_FASTCALL CThingBaseDef::Alloc()
{
    return new CThingBaseDef;
}