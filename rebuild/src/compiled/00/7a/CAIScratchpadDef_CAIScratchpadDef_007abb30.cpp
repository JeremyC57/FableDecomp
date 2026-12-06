// CAIScratchpadDef::CAIScratchpadDef() -- the private default constructor: the inlined CSubDefClassBase / CDefClassBase defaults over CResource (no def manager, flag bits clear), own vtable, four empty CCharString members
// Leaf: ??0CAIScratchpadDef@@AAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007ABB30, length 71 bytes, plain `ret`.
// Identity: Ego_r.pdb ??0CAIScratchpadDef@@AAE@XZ (0x0054BA90) and FableWin.pdb (0x01E835B0), both private; both PDBs' type
//   records list this default ctor as user-declared and private. The vtable it stores, 0x0126D014, is RTTI .?AVCAIScratchpadDef@@
//   : CSubDefClassBase. Reached from Alloc 0x004D4E07 by a tail `jmp`.
// Callees: CResource::CResource 0x009FBEC0 (??0CResource@@QAE@XZ), CCharString::CCharString() 0x0099E4B0 (x4: Action +0x64,
//   TargetName +0x6c, TableName +0x8c, SeatName +0x90).
// Model: the shared engine/CAIScratchpadDef.h (FABLE_RETAIL_CAISCRATCHPADDEF_VIRTUAL_MODEL, _CTOR_DECL, and _CCHARSTRING_MEMBERS for
//   the four members as Ego_r.pdb types them) on engine/CSubDefClassBase.h / engine/CDefClassBase.h. Retail expands the base ctors:
//   CSubDefClassBase's inline ctor (FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE) and CDefClassBase's inline private one
//   (FABLE_RETAIL_DEF_CLASS_BASE_CTORS, reached through FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND), as the landed CTCNoise ctor
//   0x00749810 does: PDefManager 0 (+0x1c), the three flag bits of +0x24 cleared by `mov al,[esi+24h] ; and al,0F8h`, and only this
//   class's vtable store left. Every other member is left for the loader.
// Re-authored (agent DEF round three): this row was a local stand-in (CDefinitionBase / CAIScratchpadDef models) that emitted the
//   public ??0CAIScratchpadDef@@QAE@XZ; no landed row bound that spelling.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CDEFCLASSBASE_CTOR_SUBDEF_FRIEND
#define FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE
#define FABLE_RETAIL_CAISCRATCHPADDEF_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISCRATCHPADDEF_CTOR_DECL
#define FABLE_RETAIL_CAISCRATCHPADDEF_CCHARSTRING_MEMBERS
#include "engine/CAIScratchpadDef.h"

CAIScratchpadDef::CAIScratchpadDef()
{
}
