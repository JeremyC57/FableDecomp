// CTCBuyableHouse::ForceCheckIfWeNeedToCreateAnything -- make the next frame update re-check the house's sign posts and rent money now
//   (FrameToNextCheckIfWeNeedToCreateAnything = CWorld::GetFrame())
// Leaf: ?ForceCheckIfWeNeedToCreateAnything@CTCBuyableHouse@@AAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BF7B0 (`push esi ; mov esi,ecx ; call 0x0049D870 ; mov [esi+34h],eax ; pop esi ; ret`).
// Identity (DEF78, F-DEF77-2): Ego_r.pdb + FableWin.pdb ?ForceCheckIfWeNeedToCreateAnything@CTCBuyableHouse@@AAEXXZ (private); Ego_r
//   0x006F7920 is the unique Ego_r byte twin (GetFrame stored to +0x34), and the retail neighbours 0x006BF810 GetRentsDue / 0x006BF920 /
//   0x006BF960 IsForSale are CTCBuyableHouse rows. Ego_r.pdb member FrameToNextCheckIfWeNeedToCreateAnything +0x34. No retail caller.
//   Was the propagated label CAIStateGroup_BuyFromSeller::BoughtSomething (the real one is Ego_r 0x0093D4B0, +0x14).
// Callee: CWorld::GetFrame 0x0049D870 (static __fastcall).
// Model: engine/CTCBuyableHouse.h (FABLE_RETAIL_CTCBUYABLEHOUSE_FRAMEUPDATE members) with the add-only nested opt-in
//   FABLE_RETAIL_CTCBUYABLEHOUSE_FORCECHECK (the private declaration); engine/CWorld.h for GetFrame.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBUYABLEHOUSE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_FRAMEUPDATE
#define FABLE_RETAIL_CTCBUYABLEHOUSE_FORCECHECK
#include "engine/ETCInterfaceType.h"
#include "engine/CTCBuyableHouse.h"
#include "engine/CWorld.h"

void CTCBuyableHouse::ForceCheckIfWeNeedToCreateAnything()
{
    FrameToNextCheckIfWeNeedToCreateAnything = CWorld::GetFrame();
}
