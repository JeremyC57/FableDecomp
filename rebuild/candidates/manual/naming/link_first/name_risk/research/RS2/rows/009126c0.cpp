// CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase() -- default constructor.
// Leaf: ??0CAIStateGroup_FlyingThingBase@@QAE@XZ
// NF472: the // Leaf: line added (comment only; the object and the graded function are unchanged) -- this row now owns the thin row 0x00913490
//   (??_GCAIStateGroup_FlyingThingBase@@UAEPAXI@Z, emitted here byte- and relocation-equal to retail), and s_unit_check needs an owner's full leaf.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009126C0, length 57 bytes.
// Callees: CBaseClass::CBaseClass @ 0x0099A2D0 and CCharString::CCharString() @ 0x0099E4B0, both reached through the
// INLINED CAIStateGroupBase constructor (base CBase ctor, CAIStateGroupBase vtable 0x01288C60, then the Name
// member at +0x0c -- the same three steps as the out-of-line copy @ 0x008FD255). Own vtable 0x0128F9BC =
// CAIStateGroup_FlyingThingBase (rtti-vtables.tsv).
//
// Shape: after the inlined base constructor the derived vtable is stored and four float members are
// initialised: m_14 = 0, m_18 = 2.0f, m_1c = 10.0f, m_20 = 10.0f. The retail scheduler hoists the shared
// 10.0f constant (one `mov eax` for +0x1c/+0x20) above the vtable store; the source is a plain initialiser
// list in declaration order. No engine header exists for this class; the layout is modelled locally on
// CAIStateGroupBase (0x14 bytes).
// NF469 (r467a, ruling r469a): retail's ~CAIStateGroupBase is the implicit one, kept once at 0x008FD288 (Ego_r / FableWin flag it
//   compiler-generated). This local model's implicit copy was not retail's (a lone jmp ~CBaseClass: the model gives Name (+0x0C) no destructor), so the destructor is declared here and the
//   object references 0x008FD288's ??1CAIStateGroupBase@@UAE@XZ like the 640 landed local models; the row's own bytes are unchanged.
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
class CAIBrain; class CCharString; class CThingAICreature; class CWorld; enum EAIStateGroupType; enum EScriptAIPriority;

class CCharString { public:
    CCharString();                              // 0x0099E4B0
};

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
 public:virtual ~CAIStateGroupBase();
    void* PBrain;                               // +0x04
    long ScriptAIPriority;                      // +0x08
    CCharString Name;                           // +0x0c
    unsigned char Terminated;                   // +0x10
    unsigned char Priority;                     // +0x11
    unsigned char Enabled;                      // +0x12
    unsigned char _pad_0x13;
    CAIStateGroupBase() : CBaseClass(), Name() { }   // inlined here (out-of-line copy @ 0x008FD255)
};

struct CAIStateGroup_FlyingThingBase : CAIStateGroupBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).

public:
    float m_heightAboveGround;                  // +0x14 = 0
    float m_speed;                              // +0x18 = 2.0f
    float m_minHeight;                          // +0x1c = 10.0f
    float m_maxHeight;                          // +0x20 = 10.0f
    CAIStateGroup_FlyingThingBase();
};

CAIStateGroup_FlyingThingBase::CAIStateGroup_FlyingThingBase()
    : CAIStateGroupBase()
    , m_heightAboveGround(0.0f)
    , m_speed(2.0f)
    , m_minHeight(10.0f)
    , m_maxHeight(10.0f)
{
}