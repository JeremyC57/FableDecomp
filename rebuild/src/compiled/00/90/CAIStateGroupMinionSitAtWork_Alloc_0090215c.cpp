// CAIStateGroup_MinionSitAtWork::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionSitAtWork (operator new 0x00BFEA1A, 0x3C bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase 0x008FF247 (out of line), then the CAIStateGroup_MinionSitAtWork vftable 0x0128B5D4
// Leaf: ?Alloc@CAIStateGroup_MinionSitAtWork@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0090215C, 36 bytes (/Os: push esi ; push 0x3c ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionSitAtWork@@SIPAVCAIStateGroupBase@@XZ; push 0x3c = sizeof(CAIStateGroup_MinionSitAtWork) (Ego_r.pdb); vftable 0x0128B5D4 (RTTI .?AVCAIStateGroup_MinionSitAtWork@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionSitAtWork's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MinionSitAtWork` inlines the implicit one, as retail does. Layout: engine/CAIStateGroup_MinionSitAtWork.h (agent BEH13: the model this row declared, moved verbatim; repoint, objects equal) on engine/CAIStateGroup_MinionSitOnSeatBase.h (its base CAIStateGroup_MinionSitOnSeatBase; Ego_r.pdb sizeof 0x3c = the base's, no own members); virtuals: one per retail vftable slot bound to a CAIStateGroup_MinionSitAtWork spelling, with that spelling's access.
//   Base chain: CAIStateGroup_MinionSitOnSeatBase on CAIStateGroup_UsesSeat (user-declared protected ctor 0x008FF1F8, Ego_r + FableWin). The base's
//     ctor is compiler-generated in Ego_r + FableWin; its VIRTUAL_MODEL branch (retail slot order 14-18, with UsesSeat's _VIRTUALS_PASS27 slot 14)
//     gets a real CIntelligentPointer<CThing> POwner (+0x34) from _REAL_POWNER, so cl keeps that ctor out of line as retail does (0x008FF247).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
#include <stddef.h>
#include "fable_compiler.h"
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionSitAtWork.h"          // the class model (agent BEH13: moved verbatim from this row into the new header)

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionSitAtWork::Alloc()
{
    return new CAIStateGroup_MinionSitAtWork;
}