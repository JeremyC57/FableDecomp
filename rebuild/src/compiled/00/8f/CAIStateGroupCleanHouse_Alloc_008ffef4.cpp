// CAIStateGroup_CleanHouse::Alloc() -- the AI state-group factory: new CAIStateGroup_CleanHouse (operator new 0x00BFEA1A, 0x28 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_Clean::CAIStateGroup_Clean 0x008FDB27 (out of line), then the CAIStateGroup_CleanHouse vftable 0x01289A9C
// Leaf: ?Alloc@CAIStateGroup_CleanHouse@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x008FFEF4, 36 bytes (/Os: push esi ; push 0x28 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_Clean::CAIStateGroup_Clean ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_CleanHouse@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_CleanHouse) (Ego_r.pdb, header assert);
//   vftable 0x01289A9C (RTTI .?AVCAIStateGroup_CleanHouse@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_CleanHouse's default ctor compiler-generated (ctorq.py), so it declares none and
//   `new CAIStateGroup_CleanHouse` inlines the implicit one, as retail does; its base's ctor ??0CAIStateGroup_Clean@@QAE@XZ is user-declared public in
//   both type records (the spelling is in one PDB name set), so it is declared (the add-only opt-in FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR, agent BEH12)
//   and called out of line, the landed row 0x008FDB27. Layout and virtuals: engine/CAIStateGroup_CleanHouse.h _VIRTUAL_MODEL on engine/CAIStateGroup_Clean.h
//   (agent BEH11); Alloc: the add-only opt-in FABLE_RETAIL_CAISTATEGROUP_CLEANHOUSE_ALLOC_DECLS (agent BEH12).
// BEST AFTER run rsA (agent BEH12): slot 13 0x00917AF0 binds rsA's PDB spelling ?InitStateGroup@CAIStateGroup_CleanHouse@@MAEXABVCWorld@@AAVCThingAICreature@@@Z.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_CLEAN_CTOR
#define FABLE_RETAIL_CAISTATEGROUP_CLEANHOUSE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_CLEANHOUSE_ALLOC_DECLS
#include "engine/CAIStateGroup_CleanHouse.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_CleanHouse::Alloc()
{
    return new CAIStateGroup_CleanHouse;
}