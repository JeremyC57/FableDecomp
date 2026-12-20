// CVillageTaskSecuritySweep::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CVillageTaskSecuritySweep inlined (the member's destructor, then the base chain down to the first user-written destructor), and operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCVillageTaskSecuritySweep@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0065DD4A, 44 bytes, thiscall, `ret 4`; reached only through vtable slot 0.
// Identity (proven): CVillageTaskSecuritySweep::`scalar deleting destructor'; evidence: vtable 0x0125A868 slot 0 (RTTI .?AVCVillageTaskSecuritySweep@@ : CVillageTaskBase : CBaseObject : CBaseClass)
// Label: the manifest's "`vector_deleting_destructor'" is propagated across byte-identical bodies (family J065: five deleting destructors of five unrelated classes).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (CreatureAssignedToTask, +0x08: the implicit ~CIntelligentPointer<const CThing>), CBaseObject::~CBaseObject 0x0099A430 (after the inline user-written ~CVillageTaskBase stores 0x0125A830), operator delete 0x00BFE9BC.
// Layout: Ego_r.pdb CVillageTaskSecuritySweep members at their PDB offsets.
// Shape: no vtable store for CVillageTaskSecuritySweep itself -- VC7.1 resets the vptr only in user-written destructors (agent952's finding, 0x006DF8C0); the stored
//   vtable 0x0125A830 belongs to the first user-written (inline) base destructor. The deleting destructor is emitted with the vtable, i.e. in a TU
//   that constructs the class: MakeOne is that construction (a modelling device); the qualified explicit destructor calls make VC7.1 define the
//   implicit destructors before it generates the deleting destructor, so the chain inlines.
#pragma optimize("s", on)
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CThing;
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#pragma pack(pop)
class CBaseObjectPointer;
#define FABLE_RETAIL_BASE_OBJECT
#include "engine/CBaseObject.h"                       // : CBaseClass, vtable 0x0129A7D8 (~ slot 0, Validate slot 1)
class CVillageTaskBase : public CBaseObject {            // Ego_r.pdb 8 bytes, vtable 0x0125A830
public:
    CVillageTaskBase();
    virtual ~CVillageTaskBase() { }                      // user-written, inline: stores 0x0125A830, then ~CBaseObject
};
#include "engine/C3DVector.h"
class CVillageTaskSecuritySweep : public CVillageTaskBase {   // vtable 0x0125A868, Ego_r.pdb 52 bytes
public:
    CIntelligentPointer<const CThing> CreatureAssignedToTask;   // +0x08
    C3DVector PositionToGoTo;                            // +0x10
    float     RadiusAroundThePositionToStay;             // +0x1C
    C3DVector PositionToLookTowards;                     // +0x20
    float     AngleToLookTowards;                        // +0x2C
    bool      HasBecomeInvalid;                          // +0x30
};
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new CVillageTaskSecuritySweep;
}
}
void KillOne(CVillageTaskSecuritySweep* p) { p->~CVillageTaskSecuritySweep(); }