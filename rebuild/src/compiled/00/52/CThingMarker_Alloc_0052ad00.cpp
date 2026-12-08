// CThingMarker::Alloc() -- the class-registry factory for CThingMarker: allocate and construct a marker thing (thing type 11 = StatGetType):
//   the physical / game-object base chain, then the CThingMarker vtable; null when the thing manager refuses the allocation
// Leaf: ?Alloc@CThingMarker@@SIPAVCClass@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052AD00, 69 bytes, `ret` (static __fastcall, no arguments, returns CClass*).
// Name: Ego_r.pdb (0x00533130) + FableWin.pdb (0x01D3F980) ?Alloc@CThingMarker@@SIPAVCClass@@XZ (header FABLE_RETAIL_CTHINGMARKER);
//   bound by the class-registry reference in CThingManager::InitThingTypes 0x00522A20.
// Callees: CThing::operator new(unsigned int, bool) 0x004C7380 (size 0xd0, flag false), CThingPhysical::CThingPhysical(unsigned long)
//   0x005296B0 (type 11), CBaseIntelligentPointer::CBaseIntelligentPointer() 0x00A01B10.
// Vtables: CThingGameObject 0x01244F7C, CIntelligentPointer<CThing> 0x01238C6C, CThingMarker 0x01245524 (bound).
// Shape: `new (false) CThingMarker` with the FableWin.pdb inline ??0CThingMarker@@QAE@XZ (CThingGameObject(StatGetType())), the same
//   opt-in set as the landed CThingMarker::Create 0x0083D460 (FABLE_RETAIL_CTHINGMARKER_CONSTRUCT, FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR)
//   plus FABLE_RETAIL_CTHINGMARKER for the Alloc declaration. No header change. The earlier hold ("needs the full CThing virtual
//   model") is answered by those landed opt-ins: no virtual-ness change is needed.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_OPERATORNEW
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGGAMEOBJECT_CTOR
#define FABLE_RETAIL_CTHINGGAMEOBJECT_LEVELSCRIPT
#define FABLE_RETAIL_CTHINGMARKER_CREATE
#define FABLE_RETAIL_CTHINGMARKER_CONSTRUCT
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPARAMSPHYSICSBASE_CTOR_BODY
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY
#define FABLE_RETAIL_CTHINGMARKER
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingGameObject.h"
#include "engine/CThingMarker.h"
#include "rebuild_abi.h"

CClass* FABLE_FASTCALL CThingMarker::Alloc()
{
    return new (false) CThingMarker;
}