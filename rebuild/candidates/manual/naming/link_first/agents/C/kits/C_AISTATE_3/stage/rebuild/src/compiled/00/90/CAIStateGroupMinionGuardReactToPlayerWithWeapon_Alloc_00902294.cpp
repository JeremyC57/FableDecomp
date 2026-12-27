// CAIStateGroup_MinionGuardReactToPlayerWithWeapon::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionGuardReactToPlayerWithWeapon (operator new 0x00BFEA1A, 0x28 bytes), then a tail jump to the out-of-line default constructor 0x008FF418 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@SIPAVCAIStateGroupBase@@XZ
// Retail: Fable.exe @ 0x00902294, 22 bytes (/Os: push 0x28 ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_MinionGuardReactToPlayerWithWeapon) (Ego_r.pdb 40 bytes);
//   ctor ??0CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF418 (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Class (account C, 2026-12-26): engine/CAIStateGroup_MinionGuardReactToPlayerWithWeapon.h in place of the local copy; retail's virtual functions and the tracked pointer with its type.
#pragma optimize("s",on)
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_GUARD_PLAYER_WEAPON_PASS32
#define FABLE_RETAIL_CAISTATEGROUP_MINIONGUARDREACTTOPLAYERWITHWEAPON_IMPLICIT_CTOR   // R1
#include "rebuild_abi.h"
// The deleting destructor of CIntelligentPointer<CThingPlayerCreature> is speed-mode code in Fable.exe (0x0044AA60), this file is size-mode code.
#include "engine/CIntelligentPointer.h"
#define FABLE_SPEED_DELETING_DTOR_ITEM CThingPlayerCreature
#include "engine/CIntelligentPointer_SpeedDeletingDtor.h"
#include "engine/CAIStateGroup_MinionGuardReactToPlayerWithWeapon.h"

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionGuardReactToPlayerWithWeapon::Alloc()
{
    return new CAIStateGroup_MinionGuardReactToPlayerWithWeapon;
}
