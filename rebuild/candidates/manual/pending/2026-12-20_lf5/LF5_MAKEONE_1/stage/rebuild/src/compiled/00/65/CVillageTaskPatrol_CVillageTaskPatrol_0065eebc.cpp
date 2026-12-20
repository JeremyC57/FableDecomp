// CVillageTaskPatrol::~CVillageTaskPatrol() -- the compiler-generated destructor of CVillageTaskPatrol: the member at +0x10 then the member at +0x08 (reverse declaration order), then the inline CVillageTaskBase::~CVillageTaskBase() (its vptr store) and a tail jump to CBaseObject::~CBaseObject()
// Leaf: ??1CVillageTaskPatrol@@UAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065EEBC, 33 bytes, thiscall, tail `jmp`.
// Identity: CVillageTaskPatrol -- proven; evidence: its only caller is the scalar deleting destructor 0x0065EEA0 in slot 0 of vtable 0x0125A900
//   (RTTI .?AVCVillageTaskPatrol@@ : CVillageTaskBase, CBaseObject, CBaseClass); FableWin.pdb names ??1CVillageTaskPatrol@@UAE@XZ; members per Ego_r.pdb CVillageTaskPatrol (PatrolStart +0x08, CreatureAssignedToTask +0x10, TaskLocked +0x18).
// Label: the manifest's "~CAIStateGroup_HoverHornetQueen" is propagated across byte-identical bodies (no CAIStateGroup_HoverHornetQueen is involved
//   except at 0x00903383).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (twice: each CIntelligentPointer member's implicit destructor is its base's, called directly), CBaseObject::~CBaseObject @ 0x0099A430 (tail jmp).
// Shape: no vptr store of CVillageTaskPatrol's own (the destructor is implicit: VC7.1 stores the vptr only in user-written destructors);
//   the members' destructors run in reverse order, then CVillageTaskBase's inline user-written destructor stores vtable 0x0125A830
//   (RTTI .?AVCVillageTaskBase@@) and the call to CBaseObject::~CBaseObject() becomes the tail `jmp`. A size-optimised TU (odd addresses, no
//   16-byte alignment): `#pragma optimize("s", on)`. The class is constructed once (MakeOne) so its vtable, scalar
//   deleting destructor and this destructor are emitted.
#pragma optimize("s", on)
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma pack(pop)
class CBaseObjectPointer;
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
class CVillageTaskBase : public CBaseObject {            // 8 bytes, vtable 0x0125A830
public:
    virtual ~CVillageTaskBase() { }
};
class CThing;
class CThingTrackNode;
class CVillageTaskPatrol : public CVillageTaskBase {
public:
    CIntelligentPointer<const CThingTrackNode> PatrolStart;   // +0x08
    CIntelligentPointer<const CThing> CreatureAssignedToTask;   // +0x10
    bool TaskLocked;                                     // +0x18
};
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne() { return new CVillageTaskPatrol; }
}