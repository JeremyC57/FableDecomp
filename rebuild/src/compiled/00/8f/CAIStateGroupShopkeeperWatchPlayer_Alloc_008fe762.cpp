// CAIStateGroup_ShopkeeperWatchPlayer::Alloc() -- the AI state-group factory: new CAIStateGroup_ShopkeeperWatchPlayer (operator new 0x00BFEA1A, 0x30 bytes), then a tail jump to the out-of-line default constructor 0x00927C00 when the block is not null
// Leaf: ?Alloc@CAIStateGroup_ShopkeeperWatchPlayer@@SIPAVCAIStateGroupBase@@XZ
// Retail: Fable.exe @ 0x008FE762, 22 bytes (/Os: push 0x30 ; call operator new ; test ; pop ; je ; mov ecx,eax ; jmp ctor ; xor eax,eax ; ret).
// Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CAIStateGroup_ShopkeeperWatchPlayer@@SIPAVCAIStateGroupBase@@XZ; push 0x30 = sizeof(CAIStateGroup_ShopkeeperWatchPlayer) (Ego_r.pdb 48 bytes);
//   ctor ??0CAIStateGroup_ShopkeeperWatchPlayer@@QAE@XZ (Ego_r.pdb + FableWin.pdb), the landed row 0x00927C00 (its // Leaf: is that spelling). R1_CTOR_FLAGS: user-declared (both).
// Layout: no engine header models CAIStateGroup_ShopkeeperWatchPlayer, so it is declared here (the no-header form of the landed CThunderBattleDef::Alloc 0x004E4624) on its RTTI
//   direct base CAIStateGroup_GazeAtWork (ghidra_out/rtti_bases.tsv), from engine/CAIStateGroup_GazeAtWork.h (its retail FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_RUNNABLE branch on CAIStateGroup_Gaze, sizeof 0x30; defines as the landed GazeAtWork Alloc 0x008FDC07); no own members (Ego_r.pdb sizeof = the base's).
//   Declared: the out-of-line ctor, Alloc. Nothing else is defined.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUP_GAZE
#define FABLE_RETAIL_CAISTATEGROUP_GAZE_UPDATE
#define FABLE_RETAIL_CAISTATEGROUP_GAZEATWORK_RUNNABLE
#include <stddef.h>
#include "fable_compiler.h"
#include "engine/CAIStateGroup_GazeAtWork.h"
#pragma optimize("s",on)
#pragma pack(push, 1)
class CAIStateGroup_ShopkeeperWatchPlayer : public CAIStateGroup_GazeAtWork {
public:
    CAIStateGroup_ShopkeeperWatchPlayer();                            // 0x00927C00
    static CAIStateGroupBase* FABLE_FASTCALL Alloc();                 // 0x008FE762


};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CAIStateGroup_ShopkeeperWatchPlayer) == 0x30);

CAIStateGroupBase* FABLE_FASTCALL CAIStateGroup_ShopkeeperWatchPlayer::Alloc()
{
    return new CAIStateGroup_ShopkeeperWatchPlayer;
}