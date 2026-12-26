// CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionBehaviourPodiumEmoteNeutral (operator new 0x00BFEA1A, 0x48 bytes) with its compiler-generated default constructor inlined: CAIStateGroup_MinionBehaviourCrowdBase::CAIStateGroup_MinionBehaviourCrowdBase 0x009009EA (out of line), then the CAIStateGroup_MinionBehaviourPodiumEmoteNeutral vftable 0x0128D16C
// Leaf: ?Alloc@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@SIPAVCAIStateGroupBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00902E3B, 36 bytes (/Os: push esi ; push 0x48 ; call operator new ; mov esi,eax ; test esi,esi ; pop ecx ; je ; mov ecx,esi ;
//   call CAIStateGroup_MinionBehaviourCrowdBase::CAIStateGroup_MinionBehaviourCrowdBase ; mov dword ptr [esi],vftable ; mov eax,esi ; pop esi ; ret ; xor eax,eax ; pop esi ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@SIPAVCAIStateGroupBase@@XZ; push 0x48 = sizeof(CAIStateGroup_MinionBehaviourPodiumEmoteNeutral) (Ego_r.pdb); vftable 0x0128D16C (RTTI .?AVCAIStateGroup_MinionBehaviourPodiumEmoteNeutral@@).
// R1 (owner, 2026-12-06): Ego_r + FableWin mark CAIStateGroup_MinionBehaviourPodiumEmoteNeutral's default ctor compiler-generated (ctorq.py), so the class declares none and
//   `new CAIStateGroup_MinionBehaviourPodiumEmoteNeutral` inlines the implicit one, as retail does. Layout: engine/CAIStateGroup_MinionBehaviourPodiumEmoteNeutral.h (agent BEH11; was declared in this row) declares it on
//   engine/CAIStateGroup_MinionBehaviourCrowdBase.h (its base; compiler-generated ctor in both PDBs, whose real CIntelligentPointer members keep it out
//   of line, 0x009009EA; the header declares it, so _R1_IMPLICIT_CTOR drops that line, BEH8 recipe), with its Ego_r.pdb members at their offsets; virtuals: the five retail vftable slots bound to CAIStateGroup_MinionBehaviourPodiumEmoteNeutral spellings (Ego_r + FableWin, UAE).
// BEST AFTER run rs1 (agent BEH9): slots 15 0x0096F570 / 17 0x0096F490 bind rs1's PDB spellings (UAE) of the landed rows.
// Port (agent BEH11, T3 beh9rs1-R522-7): this row's class model moved verbatim into the new shared header
//   engine/CAIStateGroup_MinionBehaviourPodiumEmoteNeutral.h (same macro set, same members and slots), so this class's rows share one model.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUP_MINIONBEHAVIOURCROWDBASE_R1_IMPLICIT_CTOR   // R1: the header declares the base ctor; both PDBs mark it compiler-generated
// The deleting destructor of CIntelligentPointer<const CThing> is speed-mode code in Fable.exe (0x0048A4F0), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
class CThing;
#define FABLE_SPEED_DELETING_DTOR_ITEM_DECLARED
#define FABLE_SPEED_DELETING_DTOR_ITEM const CThing
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionBehaviourPodiumEmoteNeutral.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionBehaviourPodiumEmoteNeutral::Alloc()
{
    return new CAIStateGroup_MinionBehaviourPodiumEmoteNeutral;
}