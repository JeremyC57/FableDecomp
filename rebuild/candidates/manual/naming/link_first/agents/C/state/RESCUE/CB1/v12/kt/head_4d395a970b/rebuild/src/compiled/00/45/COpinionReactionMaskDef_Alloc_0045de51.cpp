// COpinionReactionMaskDef::Alloc() -- the def factory: new COpinionReactionMaskDef (operator new 0x00BFEA1A, 0x48 bytes), then a tail jump to the out-of-line default constructor 0x00456CE1 when the block is not null
// Leaf: ?Alloc@COpinionReactionMaskDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045DE51, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@COpinionReactionMaskDef@@SIPAVCDefClassBase@@XZ;
//   push 0x48 = sizeof(COpinionReactionMaskDef) (retail push; the header asserts no size). Shape: `return new COpinionReactionMaskDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; COpinionReactionMaskDef::COpinionReactionMaskDef() 0x00456CE1 (??0COpinionReactionMaskDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_OPINION_REACTION_MASK_PASS29
#define FABLE_RETAIL_COPINIONREACTIONMASKDEF_ALLOC
#define FABLE_RETAIL_COPINIONREACTIONMASKDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/COpinionReactionMaskDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes: stlport/fable_map.h ends its own size blocks with `#pragma optimize("", on)`, which
//  returns to the command-line /O2, so a pragma above the includes would not reach Alloc)

CDefClassBase* FABLE_FASTCALL COpinionReactionMaskDef::Alloc()
{
    return new COpinionReactionMaskDef;
}