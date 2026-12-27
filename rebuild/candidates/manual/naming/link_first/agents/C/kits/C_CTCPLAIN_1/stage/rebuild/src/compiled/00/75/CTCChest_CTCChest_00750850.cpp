// CTCChest::~CTCChest() -- kills a living opening particle, then the members and the container's list of items
// Leaf: ??1CTCChest@@UAE@XZ
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x00750850, 121 bytes.
// Name: Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, CThing::Kill 0x004C9B80, CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10,
//   CCharString::~CCharString 0x0099EAE0, free 0x00BFEA14, CTCBase::~CTCBase 0x00686830.
// Class table: 0x0126957C.
// Unit: the file also has 0x007508D0, 0x00750980, as in Fable.exe.
// Compiled with /Gr: Fable.exe calls STLport's helpers of the list of items with arguments in ecx and edx (__destroy_aux 0x004DD782); STLport gives these functions no calling convention.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_VT_CTCCONTAINER
#define FABLE_RETAIL_VT_CTCCONTAINERREWARDHERO
#define FABLE_RETAIL_VT_CTCCHEST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_IS_THING_ALIVE
#define FABLE_RETAIL_CTHING_CUTSCENEPAUSE
#include "engine/CThing.h"
#include "engine/ThingAlive.h"
#include "engine/ECutsceneBehaviour.h"
#include "engine/CTCChest.h"

#pragma optimize("s", on)
namespace {   // Fidelity: scaffolding, not retail: VC7.1 writes the compiler's destructor of CTCContainer 0x004E3C6E where it is used first; here that is for size, as in Fable.exe
void DestroyContainer(CTCContainer* container) { container->CTCContainer::~CTCContainer(); }
}
#pragma optimize("", on)
// Scaffolding, not retail: the destructor and the constructor of engine/CIntelligentPointer.h once more, with the same bodies. They stand here so that the pragma at the end of the file does not
// reach the copy of the deleting destructor 0x004A9710.
template<> inline CIntelligentPointer<CThing>::~CIntelligentPointer() { }
template<> inline CIntelligentPointer<CThing>::CIntelligentPointer() { }

CTCChest::~CTCChest()
{
    if (IS_THING_ALIVE(POpenParticle))
        POpenParticle->Kill(true);
}

CTCChest::CTCChest(CThing& thing)
    : CTCContainerRewardHero(thing), ChestOpen(false)
{
    ParentThing->SetCutscenePauseBehaviour(CUTSCENE_BEHAVIOUR_NOT_PAUSED);
}

#pragma optimize("s", on)   // the copies of the vector's destructor and of the pair's deleting destructor are compiled for size, as Fable.exe has them (0x004E34B2, 0x004DA68A); the functions above are not affected
