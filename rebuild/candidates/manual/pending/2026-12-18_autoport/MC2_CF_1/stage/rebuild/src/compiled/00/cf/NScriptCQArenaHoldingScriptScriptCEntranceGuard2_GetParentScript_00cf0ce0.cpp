// NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard2::GetParentScript() const -- the entity's parent level script (ParentClass, +0x14)
// Leaf: ?GetParentScript@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@UBEPAVCScriptBase@@XZ
// Flags: /O2 /Oy /W3
// Retail: Fable.exe (TLC, VC7.1) @ 0x00CF0CE0, 4 bytes: mov eax,[ecx+14h]; ret.
// Identity (naming wave 35, family ent): reg 00cf090f "EntranceGuard2" in 00cf0790; Alloc 00cf0c40; vtable 012c6174 slot 3; PDB ?GetParentScript@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@; refs=1; Anniversary RTTI agrees (confirmed); was sub_00cf0ce0.
//   ?GetParentScript@CEntranceGuard2@CQ_ArenaHoldingScriptScript@NScript@@UBEPAVCScriptBase@@XZ in FableWin.pdb (rebuild/candidates/manual/naming/2026-11-04_anniversary/wave3/labels_alloc.tsv).
// Was: Member getter at this+0x14. __fastcall this=ecx. pack(1) keeps the field at the retail byte offset (natural alignment would shift an odd one). (catalog stand-in _gapscan, Leaf none).
// Class: the shared class model in engine/CQ_ArenaHoldingScriptScript.h (the pass33 header that the landed Alloc row also includes); no local class or counted-pointer stand-in. (pass33 respell, 2026-12-19)
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_ARENA_GUARD_MAIN_DECL_PASS33
#define FABLE_RETAIL_CQ_ARENAHOLDINGSCRIPTSCRIPT_ENTRANCEGUARD2_INLINE
#include "engine/CQ_SunnyvaleMasterData.h"
#include "engine/CQ_ArenaHoldingScriptScript.h"

CScriptBase* NScript::CQ_ArenaHoldingScriptScript::CEntranceGuard2::GetParentScript() const
{
    return &ParentClass;
}
