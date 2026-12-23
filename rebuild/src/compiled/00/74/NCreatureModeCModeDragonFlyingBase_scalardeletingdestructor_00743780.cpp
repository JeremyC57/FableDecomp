// NCreatureMode::CModeDragonFlyingBase::`scalar deleting destructor'(unsigned int) -- frees the block at +0x1c, runs the inlined CModeBase destructor (its vtable, the name string, the anim-filter member's vtable) and frees the object for flag bit 0
// Leaf: ??_GCModeDragonFlyingBase@NCreatureMode@@UAEPAXI@Z
// Respell (editor ED2, 2026-12-23): was ...@@QAEPAXI@Z; the destructor is virtual: FableWin and Ego_r list the slot under ??_E / ??_G of this class. Same bytes.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743780, 62 bytes (`ret 4`). NCreatureMode::CModeDragonFlyingBase vtable 0x01268658 slot 0.
// Callees: free @ 0x00BFEA14 (the +0x1c block), CCharString::~CCharString @ 0x0099EAE0 (+0x0c), operator delete
// @ 0x00BFE9BC. Vtables stored: 0x012673CC (CTCCreatureModeManager::CModeBase) at +0, 0x0122FFCC (CAnimFilterBase,
// the member at +8) -- the landed CModeBase ??_G 0x00739EE0 has the same tail.
// Label: "CParticleMorphs_CEntry::~CParticleMorphs_CEntry" is propagated; the vtable slot names the class.
// Shape: the destructor is the implicit one (no store of the derived vtable): the spline's control points are freed, then ~CModeBase is
//   expanded. The class is abstract (GetType), so a derived class in an anonymous namespace is constructed to make VC7.1 emit the vtable and with
//   it this deleting destructor (pick-any).
// Shared headers (editor ED2, 2026-12-23): CModeDragonFlyingBase, CModeBase, CCharString and CAnimFilterOfGroup from engine/, with the slots of the vtables; were local classes.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_GETCRC_INLINE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CANIMFILTEROFGROUP_INLINE_CTOR
#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27
#define FABLE_RETAIL_CMODEBASE_CTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#define FABLE_RETAIL_CMODEBASE_INLINE_DTOR
#define FABLE_RETAIL_DRAGONBASE_LIFETIME_PASS29
#define FABLE_RETAIL_CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR
#define FABLE_RETAIL_CMODEDRAGONFLYINGBASE_INLINE_CTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/NCreatureMode_CModeDragonFlyingBase.h"

namespace {
// Fidelity: scaffolding, not retail. Internal to this object, never called.
struct __declspec(novtable) CConcreteMode : NCreatureMode::CModeDragonFlyingBase {
    CConcreteMode(CThing& thing) : NCreatureMode::CModeDragonFlyingBase(thing) { }
    virtual unsigned long GetType() const { return 0; }
};
void* ReferenceModeDragonFlyingBase(CThing& thing) { return new CConcreteMode(thing); }
}
