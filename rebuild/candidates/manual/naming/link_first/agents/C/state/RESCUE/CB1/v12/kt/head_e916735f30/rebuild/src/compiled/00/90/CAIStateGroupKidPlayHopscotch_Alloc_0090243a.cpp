// CAIStateGroup_KidPlayHopscotch::Alloc() -- the AI state-group factory: new CAIStateGroup_KidPlayHopscotch (operator new 0x00BFEA1A, 0x68 bytes), then a tail jump to the out-of-line default constructor 0x008FFBEE when the block is not null
// Leaf: ?Alloc@CAIStateGroup_KidPlayHopscotch@@SIPAVCAIStateGroupBase@@XZ
// Retail: Fable.exe @ 0x0090243A, 22 bytes (/Os: push 0x68 ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_KidPlayHopscotch@@SIPAVCAIStateGroupBase@@XZ; push 0x68 = sizeof(CAIStateGroup_KidPlayHopscotch) (Ego_r.pdb 104 bytes);
//   ctor ??0CAIStateGroup_KidPlayHopscotch@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x008FFBEE (its // Leaf: is that spelling). R1_CTOR_FLAGS: compiler-generated (both).
// Layout: no engine header models CAIStateGroup_KidPlayHopscotch, so it is declared here (the no-header form of the landed CThunderBattleDef::Alloc 0x004E4624) on its RTTI
//   direct base CAIStateGroupBase (ghidra_out/rtti_bases.tsv), from engine/CAIStateGroupBase.h (its polymorphic FABLE_RETAIL_CAISTATEGROUPBASE branch, sizeof 0x14); own members from Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) at the retail offsets, under pack(1), opaque `unsigned char X[N]` where the type is a class (real type in the comment).
//   Declared: the out-of-line ctor, Alloc, and the pure-virtual overrides (PDB access). Nothing else is defined.
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroupBase.h"
#pragma optimize("s",on)
#pragma pack(push, 1)
class CAIStateGroup_KidPlayHopscotch : public CAIStateGroupBase {
public:
    // R1: compiler-generated in Ego_r + FableWin
    CAIStateGroup_KidPlayHopscotch();                                 // 0x008FFBEE
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                 // 0x0090243A
protected:
    virtual void Update();                                 // Ego_r.pdb + FableWin.pdb ?Update@CAIStateGroup_KidPlayHopscotch@@MAEXXZ
public:
    bool TookActionPoint;                                   // +0x14
    unsigned char PHopscotchBoard[0x8];                     // +0x15 CIntelligentPointer<CThing>
    unsigned char _pad_0x1d[0x3];                           // +0x1d
    long HopscotchStartIndex;                               // +0x20
    unsigned char StartPos[0xc];                            // +0x24 C3DVector
    unsigned char FacePos[0xc];                             // +0x30 C3DVector
    unsigned char HopscotchForwardVec[0xc];                 // +0x3c C3DVector
    unsigned char HopscotchRightVec[0xc];                   // +0x48 C3DVector
    long CreationFrame;                                     // +0x54
    long FramesPerMin;                                      // +0x58
    bool Fatigued;                                          // +0x5c
    unsigned char _pad_0x5d[0x3];                           // +0x5d
    long ActivationCount;                                   // +0x60
    float ActivationFrequency;                              // +0x64
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_KidPlayHopscotch) == 0x68);
FABLE_STATIC_ASSERT(offsetof(CAIStateGroup_KidPlayHopscotch, TookActionPoint) == 0x14);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_KidPlayHopscotch::Alloc()
{
    return new CAIStateGroup_KidPlayHopscotch;
}