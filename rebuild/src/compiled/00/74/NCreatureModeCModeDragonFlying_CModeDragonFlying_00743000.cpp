// NCreatureMode::CModeDragonFlying::~CModeDragonFlying() -- release PEndAction, destroy the filter, free the flight spline's control points (CModeDragonFlyingBase), then the inlined CModeBase destructor
// Leaf: ??1CModeDragonFlying@NCreatureMode@@UAE@XZ
// Respell (editor ED2, 2026-12-23): was ...@@QAE@XZ; the destructor is virtual: Ego_r 0x007561F0, FableWin 0x024BFCA0. Same bytes.
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members m_pObject->Data, m_pBlock->Info are the header CCountedPointer's (same offsets); the local SCountBlock (= CCPPointerInfo) members m_references->RefCount, m_pItem->DeleteFunc are the header CCPPointerInfo's (same offsets).
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743000, 121 bytes (`ret`).
// Label: the catalog's "CModeIntangible::~CModeIntangible" is a byte-twin propagation; the offsets (counted pointer
// +0x80/+0x84, filter +0x38 with its string at +0x3c, the spline block at +0x1c freed with free) are
// CModeDragonFlying's (constructor 0x007437C0; the landed CModeDragonFlyingBase ??_G 0x00743780 frees the same +0x1c).
// Callees: operator delete @ 0x00BFE9BC, ~CCharString @ 0x0099EAE0 (two strings), free @ 0x00BFEA14.
// Vtables stored: 0x0122FFCC (CAnimFilterBase at +0x38 and +8), 0x012673CC (CModeBase); neither 0x0126868C
// (CModeDragonFlying) nor 0x01268658 (CModeDragonFlyingBase): both destructors are implicit, and an implicit
// destructor stores no table of its own. Layout: retail CArray is 0x0c, so PDB offsets after the spline sit 4 bytes lower.
// Shared headers (editor ED2, 2026-12-23): CModeDragonFlying, CModeDragonFlyingBase, CModeBase, CCharString and CAnimFilterOfGroup from engine/, with the slots of the vtables; were local classes.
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
#define FABLE_RETAIL_CMODEDRAGONFLYING_IMPLICIT_DTOR
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/NCreatureMode_CModeDragonFlying.h"

// Emission harness (not a retail function): the class declares no destructor (both PDBs flag it as compiler-generated, and retail's stores no table
// of its own class); a qualified call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCModeDragonFlying(NCreatureMode::CModeDragonFlying* mode)
{
    mode->CModeDragonFlying::~CModeDragonFlying();
}
