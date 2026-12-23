// CModeWithTwoFilters_0073a5d0::~CModeWithTwoFilters_0073a5d0() -- destructor of a CModeBase-derived creature mode
// Leaf: ??1CModeDragonBase@NCreatureMode@@UAE@XZ
// Respell (editor ED2, 2026-12-23): was the made-up ??1CModeWithTwoFilters_0073a5d0@@QAE@XZ; the destructor is virtual: FableWin 0x024C0C70. Same bytes.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0073A5D0, length 49 bytes.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 on +0x28,
// CCharString::~CCharString @ 0x0099EAE0 on +0x20 followed by the CAnimFilterBase vtable store
// 0x0122FFCC at +0x1c (a named anim-filter member's inline destructor), then the inlined
// CTCCreatureModeManager::CModeBase destructor: its vtable 0x012673CC stored at +0, its own
// filter member at +0x8 destroyed the same way (string +0xc, base vtable at +0x8). No store of
// the derived vtable at entry: the destructor is the implicit one (compiler-generated in both PDBs). The manifest label
// (BalverineCornered ctor) is propagated garbage; the class is CModeDragonBase (one PDB: FableWin).
// Shared headers (editor ED2, 2026-12-23): CModeBase, CCharString and CAnimFilterOfGroup from engine/, with the slots of the vtables; were local classes.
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
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"

namespace NCreatureMode {
struct __declspec(novtable) CModeDragonBase : CTCCreatureModeManager::CModeBase {   // vtable 0x012684E0
    CAnimFilterOfGroup  Filter;             // +0x1c
    CIntelligentPointer<CThing> PTarget;    // +0x28
};
}

// Emission harness (not a retail function): the class declares no destructor (both PDBs flag it as compiler-generated, and retail's stores no table
// of its own class); a qualified call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCModeDragonBase(NCreatureMode::CModeDragonBase* mode)
{
    mode->CModeDragonBase::~CModeDragonBase();
}
