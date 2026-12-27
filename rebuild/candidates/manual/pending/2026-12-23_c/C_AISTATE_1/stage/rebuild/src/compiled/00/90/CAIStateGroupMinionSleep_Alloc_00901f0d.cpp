// CAIStateGroup_MinionSleep::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionSleep (operator new 0x00BFEA1A, 0x64 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_GoToBed::CAIStateGroup_GoToBed 0x008FEB6B (out of line), then the CAIStateGroup_MinionSleep vftable 0x0128B140
// Leaf: ?Alloc@CAIStateGroup_MinionSleep@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00901F0D, 36 bytes (/Os: push esi ; push 0x64 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_GoToBed::CAIStateGroup_GoToBed ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionSleep@@SIPAVCAIStateGroupBase@@XZ; push 0x64 = sizeof(CAIStateGroup_MinionSleep) (Ego_r.pdb); vftable 0x0128B140 (RTTI .?AVCAIStateGroup_MinionSleep@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionSleep's default ctor compiler-generated (R1_CTOR_FLAGS.tsv), so the class declares none and
//   `new CAIStateGroup_MinionSleep` inlines the implicit one, as retail does. Layout: the shared header engine/CAIStateGroup_MinionSleep.h.
//   Base: CAIStateGroup_GoToBed's default ctor is compiler-generated in Ego_r + FableWin; its retail branch (FABLE_RETAIL_CAISTATEGROUP_GOTOBED, without
//     _ALLOC_DECLS, which declares the ctor for the landed tailjmp row 0x00901EF7) constructs a real CIntelligentPointer<CThing> PBed (+0x14) and
//     CCharString BedSide (+0x30), so cl keeps the base ctor out of line as retail does (0x008FEB6B). class CThing: PBed's pointee.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GOTOBED
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSLEEP
#define FABLE_RETAIL_CAISTATEGROUP_MINIONSLEEP_R1_DECLS
class CThing;
#include "engine/CIntelligentPointer.h"
// The deleting destructor of CIntelligentPointer<CThing> is speed-mode code in Fable.exe (0x004A9710), this file is size-mode code.
#define FABLE_SPEED_DELETING_DTOR_ITEM CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionSleep.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionSleep::Alloc()
{
    return new CAIStateGroup_MinionSleep;
}