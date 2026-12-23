// CAIStateGroup_HoverWanderAroundThing::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CAIStateGroup_HoverWanderAroundThing inlined (the member's destructor, then the base chain down to the first user-written destructor), and operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCAIStateGroup_HoverWanderAroundThing@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0090292E, 44 bytes, thiscall, `ret 4`; reached only through vtable slot 0.
// Identity (proven): CAIStateGroup_HoverWanderAroundThing::`scalar deleting destructor'; evidence: vtable 0x0128D1BC slot 0 (RTTI .?AVCAIStateGroup_HoverWanderAroundThing@@ : CAIStateGroup_HoverMovementBase : CAIStateGroup_EnemyCreatureBase : CAIStateGroupBase : CBaseClass)
// Label: the manifest's "`vector_deleting_destructor'" is propagated across byte-identical bodies (family J065: five deleting destructors of five unrelated classes).
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (PThing, +0x1C: the implicit ~CIntelligentPointer<const CThingGameObject>), CAIStateGroup_EnemyCreatureBase::~CAIStateGroup_EnemyCreatureBase 0x008FD769 (after the inline user-written ~CAIStateGroup_HoverMovementBase stores 0x0128A1DC), operator delete 0x00BFE9BC.
// Layout: Ego_r.pdb CAIStateGroup_HoverWanderAroundThing / CAIStateGroup_EnemyCreatureBase / CAIStateGroupBase members at their PDB offsets.
// Shape: no vtable store for CAIStateGroup_HoverWanderAroundThing itself -- VC7.1 resets the vptr only in user-written destructors (agent952's finding, 0x006DF8C0); the stored
//   vtable 0x0128A1DC belongs to the first user-written (inline) base destructor. The deleting destructor is emitted with the vtable, i.e. in a TU
//   that constructs the class: MakeOne is that construction (a modelling device); the qualified explicit destructor calls make VC7.1 define the
//   implicit destructors before it generates the deleting destructor, so the chain inlines.
#pragma optimize("s", on)
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0
class CThing;
#pragma pack(push, 1)
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class C3DVector; class CAIBrain; class CCharString; class CThingAICreature; class CWorld; enum EAIActionRepeat; enum EAIActionReturn; enum EAIStateGroupType; enum EMovementType; enum EScriptAIPriority;
#pragma pack(pop)
class CCharString {                                      // 4 bytes: the shared string data pointer
public:
    CCharString();
    ~CCharString();                                      // 0x0099EAE0
    void* PStringData;
};
class CAIBrain;
class CThingCreatureBase;
class CThingGameObject;
enum EScriptAIPriority { };                              // Ego_r.pdb (enumerators not needed)
class CAIStateGroupBase : public CBaseClass {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual void OnActivate();
    virtual bool InitCreaturePosition();
    virtual bool AllowPriorityOverlap();
    virtual bool IsStillValid() const;
    virtual const CCharString *GetDebugText() const;
    virtual bool IsTimingCritical() const;
    virtual EAIStateGroupType GetStateGroupType() const;
protected:
    virtual void Cleanup();
    virtual void OnReplace();
    virtual bool IsRunnable();
    virtual void Update() = 0;
    virtual void InitStateGroup(const CWorld &, CThingAICreature &);
            // Ego_r.pdb 20 bytes
public:
    virtual ~CAIStateGroupBase();
    CAIBrain*         PBrain;                            // +0x04
    EScriptAIPriority ScriptAIPriority;                  // +0x08
    CCharString       Name;                              // +0x0C
    bool              Terminated;                        // +0x10
    unsigned char     Priority;                          // +0x11
    bool              Enabled;                           // +0x12
};
class CAIStateGroup_EnemyCreatureBase : public CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual void Initialise(CAIBrain &, CThingAICreature &, long, EScriptAIPriority, const CCharString &);
    virtual void OnActivate();
    virtual void Cleanup();
    virtual bool IsRunnable();
    virtual EAIStateGroupType GetStateGroupType() const;
protected:
    virtual void Init();
    virtual bool IsRunnableLeaf();
    virtual void OnActivateLeaf();
    virtual void CleanupLeaf();
    virtual float GetCombatProximity() const;
    virtual float GetCombatMinDistance() const;
    virtual bool IsCombatStateGroup() const = 0;
    virtual bool IsRequireDirectAwarenessOfThing() const;
   // Ego_r.pdb 28 bytes
public:
    virtual ~CAIStateGroup_EnemyCreatureBase();          // 0x008FD769
    CIntelligentPointer<CThingCreatureBase> PTargetThing;   // +0x14
};
class CAIStateGroup_HoverMovementBase : public CAIStateGroup_EnemyCreatureBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
protected:
    virtual ~CAIStateGroup_HoverMovementBase() { }
    virtual EAIActionReturn AIAction_MoveToPosAndFacePos(EAIActionRepeat, const C3DVector &, const C3DVector &, bool &, EMovementType);
   // Ego_r.pdb 28 bytes, vtable 0x0128A1DC
public:
    CAIStateGroup_HoverMovementBase();
protected:
};
class CAIStateGroup_HoverWanderAroundThing : public CAIStateGroup_HoverMovementBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual bool IsCombatStateGroup() const;
    virtual bool IsRunnable();
    virtual void Update();
   // vtable 0x0128D1BC, Ego_r.pdb 36 bytes
public:
    CIntelligentPointer<const CThingGameObject> PThing;  // +0x1C
};
// LF5 (link-first, LF5_MAKEONE_1): MakeOne is file-local (anonymous namespace). It was an external ?MakeOne@@YAPAXXZ that 204 landed rows
//   defined strongly (group-1 collision, LNK2005); the object is unchanged but for that helper's name (objeq under the ?A0x rename).
namespace {
void* MakeOne()
{
    return new CAIStateGroup_HoverWanderAroundThing;
}
}
void KillOne(CAIStateGroup_HoverWanderAroundThing* p) { p->~CAIStateGroup_HoverWanderAroundThing(); }