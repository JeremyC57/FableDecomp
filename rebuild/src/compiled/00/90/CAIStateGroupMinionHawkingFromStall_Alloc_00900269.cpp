// CAIStateGroup_MinionHawkingFromStall::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionHawkingFromStall (operator new 0x00BFEA1A, 0x20 bytes), then a tail jump to the out-of-line default constructor 0x00900241 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionHawkingFromStall@@SIPAVCAIStateGroupBase@@XZ
// Retail: Fable.exe @ 0x00900269, 22 bytes (/Os: push 0x20 ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionHawkingFromStall@@SIPAVCAIStateGroupBase@@XZ; push 0x20 = sizeof(CAIStateGroup_MinionHawkingFromStall) (Ego_r.pdb 32 bytes);
//   ctor ??0CAIStateGroup_MinionHawkingFromStall@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00900241 (its // Leaf: is that spelling). R1_CTOR_FLAGS: user-declared (both).
// Layout: no engine header models CAIStateGroup_MinionHawkingFromStall, so it is declared here (the no-header form of the landed CThunderBattleDef::Alloc 0x004E4624) on its RTTI
//   direct base CAIStateGroup_WorkBase<CAIStateGroupBase> (ghidra_out/rtti_bases.tsv), from engine/CAIStateGroup_WorkBase.h (the template over the polymorphic CAIStateGroupBase; no own members, sizeof 0x14); own members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) at the retail offsets, under pack(1), opaque `unsigned char X[N]` where the type is a class (real type in the comment).
//   Declared: the out-of-line ctor, Alloc, and the pure-virtual overrides (PDB access). Nothing else is defined.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_WorkBase.h"
#pragma optimize("s",on)
#pragma pack(push, 1)
class CAIStateGroup_MinionHawkingFromStall : public CAIStateGroup_WorkBase<CAIStateGroupBase> {
public:
    CAIStateGroup_MinionHawkingFromStall();                           // 0x00900241
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                 // 0x00900269
public:
    virtual void Update();                                    // Ego_r.pdb + FableWin.pdb ?Update@CAIStateGroup_MinionHawkingFromStall@@UAEXXZ
public:
    long NextHawkFrame;                                     // +0x14
    unsigned char Customer[0x8];                            // +0x18 CIntelligentPointer<CThingCreatureBase>
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionHawkingFromStall) == 0x20);
FABLE_STATIC_ASSERT(offsetof(CAIStateGroup_MinionHawkingFromStall, NextHawkFrame) == 0x14);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionHawkingFromStall::Alloc()
{
    return new CAIStateGroup_MinionHawkingFromStall;
}