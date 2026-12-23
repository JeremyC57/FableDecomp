// CTCTargetingAI::CTCTargetingAI(CThing* thing) -- CTCTargetingBase(thing), own vtable, the two creature intelligent pointers constructed, the ThingsToNotAttack list constructed
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DDA37, length 72 bytes; a frame-pointer size TU
// (`push ebp ; mov ebp,esp`, `push dword ptr [ebp+8]` pass-through, the allocator tag homed in the
// dead argument slot `lea eax,[ebp+0Bh]`): `#pragma optimize("y", off)` + `#pragma optimize("s", on)`.
// Callees: CTCTargetingBase::CTCTargetingBase(CThing&) @ 0x007F58E0, CBaseIntelligentPointer::
// CBaseIntelligentPointer() @ 0x00A01B10 (x2), the sentinel-node std::list constructor @ 0x004B8920
// (landed as CRetailList_node0x10). Vtables: 0x012411FC = CTCTargetingAI, 0x0123E7D8 =
// CIntelligentPointer<CThingCreatureBase> (rtti-vtables.tsv; held in edi for both member stores).
// Identity: the manifest label "CTCAvoidRegionExit::CTCAvoidRegionExit" is propagated; the vtable names the class.
// Layout = Ego_r.pdb CTCTargetingAI: PBestEnemyCreatureForAttack +0x38, PScriptTargetOverride +0x40,
// ThingsToNotAttack +0x48 (list, 4 bytes in retail). Shape as the landed CTCThingOwner 0x004DDAED:
// the list takes its allocator by const reference to an empty temporary with a user constructor.
// Leaf: ??0CTCTargetingAI@@QAE@AAVCThing@@@Z
// Respelled 2026-11-16: CTCTargetingBase(CThing&) (0x007F58E0, as Ego_r.pdb and FableWin.pdb spell it); this constructor too (Ego_r.pdb and FableWin.pdb).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
#define FABLE_RETAIL_CTCTARGETINGBASE_CTOR_PASS23
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#pragma optimize("y", off)
#pragma optimize("s", on)
class CThing;
class CBaseObject;


class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "engine/CTCTargetingBase.h"
class CCharString; class CThingCreatureBase; enum ECreatureInteractionType;

class CThingCreatureBase;

struct CRetailAllocator { CRetailAllocator() { } };

struct CRetailList_node0x10 {                               // retail std::list, one sentinel-node pointer
    void* head;
    CRetailList_node0x10(const CRetailAllocator& al = CRetailAllocator());   // 0x004B8920
};

class CTCTargetingAI : public CTCTargetingBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual CThingCreatureBase *GetPBestEnemyCreatureForAttack() const;
    virtual CThingCreatureBase *GetPBestCreatureForInteractionTypeWithinRangeLimit(ECreatureInteractionType, float, float) const;
    virtual CThingCreatureBase *GetPBestCreatureForInteractionType(ECreatureInteractionType) const;
 public:                  // vtable 0x012411FC
    CIntelligentPointer<CThingCreatureBase> PBestEnemyCreatureForAttack;    // +0x38
    CIntelligentPointer<CThingCreatureBase> PScriptTargetOverride;          // +0x40
    CRetailList_node0x10        ThingsToNotAttack;              // +0x48
    CTCTargetingAI(CThing& thing);
};

CTCTargetingAI::CTCTargetingAI(CThing& thing)
    : CTCTargetingBase(thing)
{
}