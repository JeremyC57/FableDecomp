// CTCTargetingPlayer::ClearPTargetLockedThing() -- drops the player's lock-on: a temporary CIntelligentPointer<CThing> set to null is copied into the locked-thing pointer (retail +0xe4) and the locked-onto-enemy flag (retail +0xf4) is cleared
// Leaf: ?ClearPTargetLockedThing@CTCTargetingPlayer@@QAEXXZ
// NF539 (2026-11-30; item 5): the registered descriptive self ?ClearLockedTarget@CTCTargetingPlayer@@QAEXXZ respelled to Ego_r.pdb /
//   FableWin.pdb ?ClearPTargetLockedThing@CTCTargetingPlayer@@QAEXXZ. Second source: the member it clears, retail +0xe4, is Ego_r
//   CTCTargetingPlayer +0xec PTargetLockedThing (CIntelligentPointer<CThing>; the two 16-byte PDB vectors before it are 12 bytes in
//   retail), with LockedOntoEnemy; Ego_r tc_targeting_player.obj #16, 76 B = retail 76 B. Caller 0x00635840 respelled with it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00802650, length 76 bytes (+4 int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, GetPItem @ 0x00A01B50, SetPItem @ 0x00A01B90,
// ~CBaseIntelligentPointer @ 0x00A01C10; the temporary's vtable is the CIntelligentPointer<CThing> copy 0x01238C6C.
// Label: the manifest "CTCScriptedControl::ClearLocked" is propagated (same body shape, other offsets). The only caller is
// CPlayer::UninitModeZTarget (0x006359A5), which looks up thing component 8 of the player creature, and the neighbours
// 0x00802420..0x00802610 are CTCTargetingPlayer methods.
// Shape: the assignment of a CThing* builds a temporary CIntelligentPointer<CThing> (base constructor, class table 0x01238C6C, SetPItem),
//   the inline operator= copies it (GetPItem, SetPItem) and the temporary is destroyed by the base destructor
//   before the flag is cleared.
// The class and its members come from the shared header.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CDEFPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_VSLOTS3
#define FABLE_RETAIL_CTCTARGETINGPLAYER_CLEARPTARGETLOCKEDTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CThing.h"
#include "engine/CTCTargetingPlayer.h"

void CTCTargetingPlayer::ClearPTargetLockedThing()
{
    PTargetLockedThing = 0;
    LockedOntoEnemy = false;
}
