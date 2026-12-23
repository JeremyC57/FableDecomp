// NCreatureMode::CModeDragonFlyingBase::~CModeDragonFlyingBase() -- free the flight spline's control points, then the CModeBase part: its vtable, the weapon anim filter's group string and the filter's base vtable
// Leaf: ??1CModeDragonFlyingBase@NCreatureMode@@UAE@XZ
// Respell (editor ED2, 2026-12-23): was ...@@QAE@XZ; the destructor is virtual: FableWin 0x024BFBC0. Same bytes.
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CArray wave: the local CArray (an empty public std::vector<T>) and its STLport stand-ins replaced by the shared engine/CArray.h (Lionhead's array: a public STLport 4.6 vector<T>, 12 bytes, no fields of its own). STLport algorithm / construct helpers and placement new come from the header's model (<new>).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00742FD0, 42 bytes (+ int3 padding).
// Caller: 0x00743960, the scalar deleting destructor of the derived CModeDragonStrafe (it destroys
// the strafe's own CAnimFilterOfGroup at +0x38 first, then calls this base destructor).
// Callees: free @ 0x00BFEA14 (CRT; CArray storage is malloc/free), ~CCharString @ 0x0099EAE0.
// Vtables: CTCCreatureModeManager::CModeBase 0x012673CC (+0x00), CAnimFilterBase 0x0122FFCC (+0x08).
// Layout (Ego_r.pdb): CModeBase (28 bytes) = vptr +0, ParentThing +4, CAnimFilterOfGroup
// WeaponBasedFilter +8 (vptr, CCharString Group +0xc, GroupCRC +0x10), FramesBeforeRemovingSelf
// +0x14, Active +0x18; CModeDragonFlyingBase adds CCardinalSpline FlightSpline +0x1c (CArray<C3DVector>
// ControlPoints whose data pointer is the first dword), SplinePercentageComplete, LegAnimAlpha.
// Shape: no vtable store at entry: the destructor is the implicit one (compiler-generated in both PDBs; same store pattern as
// the landed 0x008CC280 mode destructor); the spline member's inline CArray destructor frees its
// data (`if (Data) free(Data)`, no reset); ~CModeBase is an empty inline user destructor (its vtable
// store), its filter member's implicit destructor runs the string dtor and then the empty inline
// CAnimFilterBase destructor stores the base vtable at +8.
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
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/CAnimFilterOfGroup.h"
#include "engine/NCreatureMode_CModeDragonFlyingBase.h"

// Emission harness (not a retail function): the class declares no destructor (both PDBs flag it as compiler-generated, and retail's stores no table
// of its own class); a qualified call makes VC7.1 emit the implicit destructor's COMDAT, as the deleting destructor's call does in retail.
void DestroyCModeDragonFlyingBase(NCreatureMode::CModeDragonFlyingBase* mode)
{
    mode->CModeDragonFlyingBase::~CModeDragonFlyingBase();
}
