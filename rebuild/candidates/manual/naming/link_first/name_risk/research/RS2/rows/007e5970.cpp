// CTCLifeTimer::CTCLifeTimer(CThing& owner) -- construct the life timer component: CTCBase(owner), FramesLeft -1, FadeOutBeforeKill false, PerformOnDie true, then force the owner to update every frame
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E5970, length 50 bytes.
// Leaf: ??0CTCLifeTimer
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCLifeTimer@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCLifeTimer@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800, CThing::SetForceFrameUpdate(bool) @ 0x004C7C60. Vtable: CTCLifeTimer
// @ 0x012706A4 (RTTI). Layout: PDB CTCLifeTimer (0x14): the CTCBase owner at +4, FramesLeft +0x0c, FadeOutBeforeKill +0x10,
// PerformOnDie +0x11. No engine header exists; local model.
// Shape: the initialisers follow the vtable store in declaration order, the owner pointer and the call's `push 1` are
// hoisted above them; the argument is loaded into eax and pushed (speed TU).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#include "engine/CThing.h"
class CCharString; class CEnginePrimitivePrepareInfo; class CPersistContext; class CTCBase; class CTCParamsBase; enum ETCInterfaceType;
namespace NTCMessages { class CMessageBase; }

class CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CTCBase();
protected:
    virtual void OnSerialise(CPersistContext &, bool);
public:
    virtual void OnRemove();
    virtual void ConstructFromParams(const CTCParamsBase &);
    virtual void OnCreate();
    virtual void InitialActivate();
    virtual void OnInitialActivate();
    virtual void RenderUpdate(float);
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void BulletTimeFrameUpdate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void Copy(const CTCBase &);
    virtual void OnDie();
    virtual void OnKill();
    virtual void OnLevelUnload();
    virtual void OnSetInLimbo(bool);
    virtual bool Validate(CCharString &) const;
    virtual bool IsFreeForDeletion() const;
    virtual bool IsSerialiseCreatable() const;
    virtual bool IsSerialisableForHeroState() const;
    virtual ETCInterfaceType GetInterfaceType() const = 0;
    virtual CCharString GetClassTypeName() const = 0;
    virtual bool IsComponentSerialisable() const;
    virtual bool IsDriver() const;
    virtual bool IsCopyable() const;
    virtual void GlobalUpdate(bool);
    virtual void HandleMessage(const NTCMessages::CMessageBase &);
 public:
    CTCBase(CThing& owner);                        // 0x00686800
    CThing* m_pThing;                              // +0x04
    long    m_baseWord;                            // +0x08
};

class CTCLifeTimer : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
 public:
    long FramesLeft;                               // +0x0c
    bool FadeOutBeforeKill;                        // +0x10
    bool PerformOnDie;                             // +0x11
    CTCLifeTimer(CThing& owner);
};

CTCLifeTimer::CTCLifeTimer(CThing& owner)
    : CTCBase(owner), FramesLeft(-1), FadeOutBeforeKill(false), PerformOnDie(true)
{
    m_pThing->SetForceFrameUpdate(true);
}