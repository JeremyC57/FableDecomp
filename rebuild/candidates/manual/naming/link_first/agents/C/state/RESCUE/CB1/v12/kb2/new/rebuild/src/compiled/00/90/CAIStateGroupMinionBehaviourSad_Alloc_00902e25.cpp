// CAIStateGroup_MinionBehaviourSad::Alloc() -- the AI state-group factory: new CAIStateGroup_MinionBehaviourSad (operator new 0x00BFEA1A, 0x44 bytes), then a tail jump to the out-of-line default constructor 0x00902825 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_MinionBehaviourSad@@SIPAVCAIStateGroupBase@@XZ
// Retail: Fable.exe @ 0x00902E25, 22 bytes (/Os: push 0x44 ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_MinionBehaviourSad@@SIPAVCAIStateGroupBase@@XZ; push 0x44 = sizeof(CAIStateGroup_MinionBehaviourSad) (Ego_r.pdb 68 bytes);
//   ctor ??0CAIStateGroup_MinionBehaviourSad@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00902825 (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Layout: no engine header models CAIStateGroup_MinionBehaviourSad, so it is declared here (the no-header form of the landed CThunderBattleDef::Alloc 0x004E4624) on its RTTI
//   direct base CAIStateGroupBehaviourBase (ghidra_out/rtti_bases.tsv), from engine/CAIStateGroupBehaviourBase.h (its retail FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE branch, sizeof 0x34; preamble after the landed base row 0x009578A0); own members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) at the retail offsets, under pack(1), opaque `unsigned char X[N]` where the type is a class (real type in the comment).
//   Declared: the out-of-line ctor, Alloc, and the pure-virtual overrides (PDB access). Nothing else is defined.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CThing.h"
#include "engine/CAIStateGroupBehaviourBase.h"
#pragma optimize("s",on)
#pragma pack(push, 1)
class CAIStateGroup_MinionBehaviourSad : public CAIStateGroupBehaviourBase {
public:
    // R1: compiler-generated in Ego_r + FableWin
    CAIStateGroup_MinionBehaviourSad();                               // 0x00902825
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                 // 0x00902E25
public:
    virtual void Update();                                    // Ego_r.pdb + FableWin.pdb ?Update@CAIStateGroup_MinionBehaviourSad@@UAEXXZ
public:
    virtual EReactionSpeechType GetLeafConfrontationSpeech() const;// FableWin.pdb ?GetLeafConfrontationSpeech@CAIStateGroup_MinionBehaviourSad@@UBE?AW4EReactionSpeechType@@XZ
public:
    virtual bool IsRunnableLeaf();                            // Ego_r.pdb + FableWin.pdb ?IsRunnableLeaf@CAIStateGroup_MinionBehaviourSad@@UAE_NXZ
public:
    unsigned char PSadBecauseOfThing[0x8];                  // +0x34 CIntelligentPointer<CThing const>
    bool Mourning;                                          // +0x3c
    bool WasMourning;                                       // +0x3d
    unsigned char _pad_0x3e[0x2];                           // +0x3e
    float NextSpeakTime;                                    // +0x40
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_MinionBehaviourSad) == 0x44);
FABLE_STATIC_ASSERT(offsetof(CAIStateGroup_MinionBehaviourSad, PSadBecauseOfThing) == 0x34);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_MinionBehaviourSad::Alloc()
{
    return new CAIStateGroup_MinionBehaviourSad;
}