// CTCBob::CTCBob(CThing& owner) -- CTCBase(owner), this class's vtable, then tell the owner thing how to behave in cutscenes (behaviour 2)
// Leaf: ??0CTCBob@@QAE@AAVCThing@@@Z
// Naming (NF456, r454b): the constructor takes `CThing&`, ??0CTCBob@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCBob@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
//
// Retail 0x00787750, 35 bytes (`ret 4`). Callees: CTCBase::CTCBase(CThing*) @ 0x00686800 (the chunk
// label "CEngineSubPrimitive2DClockSprite" is propagated), CThing::SetCutscenePauseBehaviour(
// ECutsceneBehaviour) @ 0x004C78A0 on the parent thing. Vtable 0x0126B76C = CTCBob (rtti-vtables.tsv).
// Shape: a constructor body call on ParentThing (+0x04); VC7.1 schedules the vtable store between the
// `mov ecx,[esi+4] ; push 2` argument setup and the call. Rhset/Pos/ForceVisible are not touched
// here (OnInitialActivate 0x00787780 fills them), so no member initialisers.

#define FABLE_RETAIL_CTCBASE
#include "engine/ECutsceneBehaviour.h"
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing
{ public:
    void SetCutscenePauseBehaviour(ECutsceneBehaviour behaviour);  // 0x004C78A0 ?SetCutscenePauseBehaviour@CThing@@QAEXW4ECutsceneBehaviour@@@Z
};

#include "engine/C3DVector.h"
class CRightHandedSet { public: C3DVector Forward, Up; };

#pragma pack(push, 1)

class CTCBob : public CTCBase                             // vtable 0x0126B76C
{
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
public:
    CRightHandedSet Rhset;                          // +0x0c
    C3DVector       Pos;                            // +0x24
    bool            ForceVisible;                   // +0x30

    CTCBob(CThing& owner);
};
#pragma pack(pop)

CTCBob::CTCBob(CThing& owner)
    : CTCBase(owner)
{
    ParentThing->SetCutscenePauseBehaviour(CUTSCENE_BEHAVIOUR_NOT_PAUSED);
}