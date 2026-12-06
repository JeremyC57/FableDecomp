// CAIStateGroup_MinionReactToUnconsciousPerson::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionReactToUnconsciousPerson (operator new 0x00BFEA1A, 0x1C bytes), then a tail jump to the out-of-line default constructor 0x008FF0E4 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionReactToUnconsciousPerson@@SIPAVCAIStateGroupBase@@XZ
// Retail: Fable.exe @ 0x009020F6, 22 bytes (/Os: push 0x1c ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionReactToUnconsciousPerson@@SIPAVCAIStateGroupBase@@XZ; push 0x1c = sizeof(CAIStateGroup_MinionReactToUnconsciousPerson) (Ego_r.pdb 28 bytes);
//   ctor ??0CAIStateGroup_MinionReactToUnconsciousPerson@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FF0E4 (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Layout: no engine header models CAIStateGroup_MinionReactToUnconsciousPerson, so it is declared here (the no-header form of the landed CThunderBattleDef::Alloc 0x004E4624) on its RTTI
//   direct base CAIStateGroupBase (ghidra_out/rtti_bases.tsv), from engine/CAIStateGroupBase.h (its polymorphic FABLE_RETAIL_CAISTATEGROUPBASE branch, sizeof 0x14); own members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) at the retail offsets, under pack(1), opaque `unsigned char X[N]` where the type is a class (real type in the comment).
//   Declared: the out-of-line ctor, Alloc, and the pure-virtual overrides (PDB access). Nothing else is defined.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#pragma optimize("s",on)
#pragma pack(push, 1)
class CAIStateGroup_MinionReactToUnconsciousPerson : public CAIStateGroupBase {
public:
    // R1: compiler-generated in Ego_r + FableWin
    CAIStateGroup_MinionReactToUnconsciousPerson();                   // 0x008FF0E4
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                 // 0x009020F6
public:
    virtual void Update();                                    // Ego_r.pdb + FableWin.pdb ?Update@CAIStateGroup_MinionReactToUnconsciousPerson@@UAEXXZ
public:
    unsigned char PUnconsciousPerson[0x8];                  // +0x14 CIntelligentPointer<CThingCreatureBase>
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionReactToUnconsciousPerson) == 0x1c);
FABLE_STATIC_ASSERT(offsetof(CAIStateGroup_MinionReactToUnconsciousPerson, PUnconsciousPerson) == 0x14);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionReactToUnconsciousPerson::Alloc()
{
    return new CAIStateGroup_MinionReactToUnconsciousPerson;
}