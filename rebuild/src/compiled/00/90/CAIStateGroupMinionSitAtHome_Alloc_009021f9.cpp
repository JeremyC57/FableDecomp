// CAIStateGroup_MinionSitAtHome::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionSitAtHome (operator new 0x00BFEA1A, 0x40 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase 0x008FF247 (out of line), then the CAIStateGroup_MinionSitAtHome vftable 0x0128B6C4
// Leaf: ?Alloc@CAIStateGroup_MinionSitAtHome@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x009021F9, 36 bytes (/Os: push esi ; push 0x40 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MinionSitOnSeatBase::CAIStateGroup_MinionSitOnSeatBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionSitAtHome@@SIPAVCAIStateGroupBase@@XZ; push 0x40 = sizeof(CAIStateGroup_MinionSitAtHome) (Ego_r.pdb); vftable 0x0128B6C4 (RTTI .?AVCAIStateGroup_MinionSitAtHome@@).
// BEST AFTER run rs1 (agent BEH9): slot 14 0x00938ED0 binds rs1's PDB spelling (MBE_NXZ) of the landed row.
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionSitAtHome's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MinionSitAtHome` inlines the implicit one, as retail does. Layout: engine/CAIStateGroup_MinionSitAtHome.h (agent BEH11; was declared in this row) declares it on engine/CAIStateGroup_MinionSitOnSeatBase.h (its base CAIStateGroup_MinionSitOnSeatBase; Ego_r.pdb sizeof 0x40: the base (0x3c) plus FrameToStopSitting +0x3c); virtuals: one per retail vftable slot bound to a CAIStateGroup_MinionSitAtHome spelling, with that spelling's access.
//   Base chain: CAIStateGroup_MinionSitOnSeatBase on CAIStateGroup_UsesSeat (user-declared protected ctor 0x008FF1F8, Ego_r + FableWin). The base's
//     ctor is compiler-generated in Ego_r + FableWin; its VIRTUAL_MODEL branch (retail slot order 14-18, with UsesSeat's _VIRTUALS_PASS27 slot 14)
//     gets a real CIntelligentPointer<CThing> POwner (+0x34) from _REAL_POWNER, so cl keeps that ctor out of line as retail does (0x008FF247).
// Port (agent BEH11, T3 beh9rs1-R522-7): this row's class model moved verbatim into the new shared header
//   engine/CAIStateGroup_MinionSitAtHome.h (same macro set, members and slots), so this class's rows share one model.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_USESSEAT_VIRTUALS_PASS27
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_VIRTUAL_MODEL
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSITONSEATBASE_REAL_POWNER
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionSitAtHome.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionSitAtHome::Alloc()
{
    return new CAIStateGroup_MinionSitAtHome;
}