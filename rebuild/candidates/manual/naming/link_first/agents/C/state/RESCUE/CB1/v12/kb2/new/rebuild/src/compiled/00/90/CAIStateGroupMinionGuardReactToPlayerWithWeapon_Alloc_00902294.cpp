// CAIStateGroup_MinionGuardReactToPlayerWithWeapon::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionGuardReactToPlayerWithWeapon (operator new 0x00BFEA1A, 0x28 bytes), then a tail jump to the out-of-line default constructor 0x008FF418 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@SIPAVCAIStateGroupBase@@XZ
// Retail: Fable.exe @ 0x00902294, 22 bytes (/Os: push 0x28 ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@SIPAVCAIStateGroupBase@@XZ; push 0x28 = sizeof(CAIStateGroup_MinionGuardReactToPlayerWithWeapon) (Ego_r.pdb 40 bytes);
//   ctor ??0CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF418 (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Layout: no engine header models CAIStateGroup_MinionGuardReactToPlayerWithWeapon, so it is declared here (the no-header form of the landed CThunderBattleDef::Alloc 0x004E4624) on its RTTI
//   direct base CAIStateGroupBase (ghidra_out/rtti_bases.tsv), from engine/CAIStateGroupBase.h (its polymorphic FABLE_RETAIL_CAISTATEGROUPBASE branch, sizeof 0x14); own members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) at the retail offsets, under pack(1), opaque `unsigned char X[N]` where the type is a class (real type in the comment).
//   Declared: the out-of-line ctor, Alloc, and the pure-virtual overrides (PDB access). Nothing else is defined.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#pragma optimize("s",on)
#pragma pack(push, 1)
class CAIStateGroup_MinionGuardReactToPlayerWithWeapon : public CAIStateGroupBase {
public:
    // R1: compiler-generated in Ego_r + FableWin
    CAIStateGroup_MinionGuardReactToPlayerWithWeapon();               // 0x008FF418
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                 // 0x00902294
public:
    virtual void Update();                                    // Ego_r.pdb + FableWin.pdb ?Update@CAIStateGroup_MinionGuardReactToPlayerWithWeapon@@UAEXXZ
public:
    long NumberOfTimesPlayerTold;                           // +0x14
    unsigned long FrameLastToldPlayer;                      // +0x18
    unsigned long LastMessageHeard;                         // +0x1c
    unsigned char Player[0x8];                              // +0x20 CIntelligentPointer<CThingPlayerCreature>
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionGuardReactToPlayerWithWeapon) == 0x28);
FABLE_STATIC_ASSERT(offsetof(CAIStateGroup_MinionGuardReactToPlayerWithWeapon, NumberOfTimesPlayerTold) == 0x14);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionGuardReactToPlayerWithWeapon::Alloc()
{
    return new CAIStateGroup_MinionGuardReactToPlayerWithWeapon;
}