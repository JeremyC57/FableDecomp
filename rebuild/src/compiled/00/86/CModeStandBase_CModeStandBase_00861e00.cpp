// CModeStandBase::CModeStandBase(CThing& parent) -- creature stand/locomotion mode: base mode, zeroed counters and speeds, empty anims
// Leaf: ??0CModeStandBase@@QAE@AAVCThing@@@Z
// Naming (agent BEH standbase run, 2026-12-06; T3 nf314): the self is the PDB ??0CModeStandBase@@QAE@AAVCThing@@@Z (Ego_r.pdb + FableWin.pdb; was the `CThing*` spelling); its base call to 0x0073EAC0 passes `&parent` to the unchanged row-local CModeBase(CThing*) (that half waits: runs/standbase README). Rename only: the object equals HEAD's under that map.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00861E00, length 91 bytes (+5 int3). Vtable 0x01276D8C (RTTI CModeStandBase);
// the manifest label "CTCCreatureNavigation::CTCCreatureNavigation" is propagated.
// Callees: CTCCreatureModeManager::CModeBase::CModeBase(CThing&) @ 0x0073EAC0, CCharString::CCharString() @ 0x0099E4B0.
// Model: the PDB members of CModeStandBase (engine/CModeStandBase.h, sizeof 0x68, offsets identical in retail) as a local
// polymorphic class -- the generated header is a flat POD and cannot carry the base constructor and vtable. The six
// CCountedPointer<CAnimEntryLite> members are {Data, Info} pairs with an inline zeroing constructor.
// Shape: base constructor, then the derived vtable store, the scalar initialisers from one zero register (ebx, the bool
// as bl), the PoseAnimName constructor, then the twelve counted-pointer words.
// Shared headers (editor ED2, 2026-12-23): CModeBase and CCharString from engine/, with the slots of the vtables; were local classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CTCCREATUREMODEMANAGER_NO_CONTAINERS
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CModeStandBase.h"

CModeStandBase::CModeStandBase(CThing& parent)
    : CModeBase(parent), IdleCounter(0), FramesToKeepUpdatingMovement(0), ForceAddNewAnims(false),
      MaxRunSpeed(0.0f), MaxJogSpeed(0.0f), MaxWalkSpeed(0.0f)
{
}
