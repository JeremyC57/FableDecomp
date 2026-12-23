// CModeStandBase::~CModeStandBase() -- release the six stand/walk/jog/run animation counted pointers (last first), destroy PoseAnimName, then the inlined
//   CModeBase destructor (weapon filter's group string and both vtable stores)
// Leaf: ??1CModeStandBase@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0073D860, 278 bytes (`ret`).
// Name: Ego_r.pdb and FableWin.pdb, both virtual; was spelt ...@@QAE@XZ (editors ED2 and ED1, 2026-12-23). Slot 0 of the class's table is 0x00863110, which calls this.
// Callees: operator delete @ 0x00BFE9BC (each count block), ~CCharString @ 0x0099EAE0 (PoseAnimName, the filter's group).
// Vtables stored: 0x012673CC (CTCCreatureModeManager::CModeBase), 0x0122FFCC (CAnimFilterBase, the filter at +8), never CModeStandBase's own: the class is
//   abstract and declared `novtable` (as in the landed CModeSleepBed destructor 0x0084B840). The word stands on a forward declaration, so the shared class stays as it is.
// Classes: engine/CModeStandBase.h and engine/CTCCreatureModeManager.h (Ego_r.pdb layout, 0x68 bytes); the row's own copies of them are gone.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODESTANDBASE
#define FABLE_RETAIL_CMODESTANDBASE_ACTIVATE
#define FABLE_RETAIL_CMODESTANDBASE_DEACTIVATE
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27   // its deleting destructor as 0x0041CCE4
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_CMODESTANDBASE_PASS22_VTABLE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
class __declspec(novtable) CModeStandBase;
#include "engine/CModeStandBase.h"

CModeStandBase::~CModeStandBase()
{
}
