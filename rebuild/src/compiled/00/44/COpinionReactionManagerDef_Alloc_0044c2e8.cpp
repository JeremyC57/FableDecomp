// COpinionReactionManagerDef::Alloc() -- the def factory: new COpinionReactionManagerDef (operator new 0x00BFEA1A, 0x32C bytes), then a tail jump to the out-of-line default constructor 0x00679560 when the block is not null
// Leaf: ?Alloc@COpinionReactionManagerDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0044C2E8, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@COpinionReactionManagerDef@@SIPAVCDefClassBase@@XZ;
//   push 0x32C = sizeof(COpinionReactionManagerDef) (retail push; the header asserts no size). Shape: `return new COpinionReactionManagerDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; COpinionReactionManagerDef::COpinionReactionManagerDef() 0x00679560 (??0COpinionReactionManagerDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: user-declared (FableWin.pdb), user-declared (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_OPINION_STRENGTH_PASS26
#define FABLE_RETAIL_COPINIONREACTIONMANAGERDEF_ALLOC
#define FABLE_RETAIL_COPINIONREACTIONMANAGERDEF_DEF_OVERRIDES
#include "fable_string.h"
#include "engine/CDataOutputStream.h"
#include "engine/COpinionReactionManagerDef.h"

CDefClassBase* FABLE_FASTCALL COpinionReactionManagerDef::Alloc()
{
    return new COpinionReactionManagerDef;
}