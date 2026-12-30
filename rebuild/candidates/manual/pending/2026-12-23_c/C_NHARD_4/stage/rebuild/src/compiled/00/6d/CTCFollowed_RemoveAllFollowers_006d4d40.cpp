// CTCFollowed::RemoveAllFollowers() -- empty the follower and AI-follower lists and refresh the player GUI
// Leaf: ?RemoveAllFollowers@CTCFollowed@@QAEXXZ
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006D4D40, length 34 bytes.
// Callees: list<CIntelligentPointer<CThing>>::clear() @ 0x004B8050 and list<CIntelligentPointer<CThingAICreature>>::clear()
// @ 0x00510D40 (landed: destroy each value through its virtual destructor, free the node,
// relink the sentinel), CPlayerGui::UpdateMiniMapMarkers(bool) @ 0x004378C0 on the game UI singleton @ 0x013B8790 (landed).
// Layout: PDB CTCFollowed (56 bytes): Followers +0xc, AIFollowers +0x18 -- retail lists are a single sentinel pointer
// (PDB 12 bytes), so AIFollowers sits at +0x10.
// Shape: two out-of-line clears on member addresses (`lea ecx,[esi+0Ch]`, `lea ecx,[esi+10h]`), then the global loaded
// into ecx BEFORE the `push 0` (the call cannot be a tail jump: it pops an argument this function does not have).
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CPLAYERGUI
#include "engine/ETCInterfaceType.h"
#include "fable_string.h"
#include "engine/CTCFollowed.h"
#include "engine/CTBaseSingletonNoDefaultAlloc.h"
#include "engine/CPlayerGui.h"

void CTCFollowed::RemoveAllFollowers()
{
    Followers.clear();
    AIFollowers.clear();
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().UpdateMiniMapMarkers(false);
}