// CTCContainerRewardHero::CTCContainerRewardHero(CThing& thing) -- the container with an empty list of items, the reward enabled and objects that time out
// Leaf: ??0CTCContainerRewardHero@@QAE@AAVCThing@@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0074E6B0, 44 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CTCBase::CTCBase 0x00686800.
// Class table: 0x01269424.
// Unit: the file also has 0x0074FDE0, 0x0074FE30, as in Fable.exe.
// Compiled with /Gr: Fable.exe calls STLport's helpers of the list of items with arguments in ecx and edx (__destroy_aux 0x004DD782, called at 0x004E34C0 and in 0x0074FDE0); STLport gives
//   these functions no calling convention. The last line makes the template copies of this file size copies, as in Fable.exe.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCONTAINER
#define FABLE_RETAIL_VT_CTCCONTAINERREWARDHERO
#include "engine/ETCInterfaceType.h"
#include "engine/CTCContainerRewardHero.h"

#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail: VC7.1 writes the compiler's destructor of CTCContainer 0x004E3C6E where it is used first; here that is for size, as in Fable.exe
void DestroyContainer(CTCContainer* container) { container->CTCContainer::~CTCContainer(); }
}
#pragma optimize("", on)

inline CTCContainer::CTCContainer(CThing& thing) : CTCBase(thing) { }

CTCContainerRewardHero::CTCContainerRewardHero(CThing& thing)
    : CTCContainer(thing), Enabled(true), CreateObjectsThatTimeOut(true)
{
}

#pragma optimize("s", on)   // the template copies of this file are size copies, as in retail
