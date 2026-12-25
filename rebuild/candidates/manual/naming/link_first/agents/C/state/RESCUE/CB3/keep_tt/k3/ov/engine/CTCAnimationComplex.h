#ifndef FABLE_ENGINE_CTCANIMATIONCOMPLEX_H
#define FABLE_ENGINE_CTCANIMATIONCOMPLEX_H
// CTCAnimationComplex (new shared header, chunk 1006, row 0x005B3E4E CTCInventoryClothing::GlobalUpdate): the animation component
// (RTTI .?AVCTCAnimationComplex@@ : CTCAnimationBase : CTCBase; Ego_r.pdb sizeof 0x10, PAnimation +0x0C; members not modelled).
// StatGetInterfaceType: TCI_ANIMATION (90; the `push 5Ah ; pop edi` of the caller's inline GetTC, 0x005B3F95). Out of line:
// ?GetAnimation@CTCAnimationComplex@@QAEAAVCAnimateThing@@XZ (Ego_r.pdb / FableWin.pdb, retail 0x0070B460). Declarations only.
#ifdef FABLE_RETAIL_CTCANIMATIONCOMPLEX_FULL
// Full-class opt-in (Codex pass 17, helper header of row 0x004C1060 GetFocalPos): the retail 16-byte class on its real base
// CTCAnimationBase with its virtuals (native ctor 0x0070B3F0) and the inline PeekAnimation reading PAnimation +0x0C.
#include "engine/CTCAnimationBase.h"
#include "engine/CAnimateThing.h"
// Original16-byte class; native ctor70B3F0 and original PeekAnimation read PAnimation+Ch.
#ifdef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
class C3DAnimationBlendState; class CCharString;
#endif
class CTCAnimationComplex : public CTCAnimationBase {
#ifdef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCAnimationComplex();
    virtual void GetInterpolatedMeshAnim(C3DAnimationBlendState &, float) const;
    virtual void GetMeshAnims(C3DAnimationBlendState &, C3DAnimationBlendState &) const;
    virtual void OnCreate();
    virtual void OnFrameUpdate();
    virtual bool HasFrameUpdate() const;
#endif
public:
 CTCAnimationComplex(CThing&);
#ifndef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
 virtual ~CTCAnimationComplex();
#endif
#ifndef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
 virtual CCharString GetClassTypeName()const;
#endif
#ifndef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
 virtual void GetInterpolatedMeshAnim(C3DAnimationBlendState&,float)const;
#endif
#ifndef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
 virtual void GetMeshAnims(C3DAnimationBlendState&,C3DAnimationBlendState&)const;
#endif
 const CAnimateThing& PeekAnimation()const;
#ifdef FABLE_RETAIL_CTCANIMATIONCOMPLEX_GETANIMATION_PASS26
 CAnimateThing& GetAnimation(); // Both original PDBs, native0070b460.
#endif
#ifdef FABLE_RETAIL_CTCANIMATIONCOMPLEX_ONCREATE
 // Nested opt-in (agentNF11, row 0x0070B4D0): Ego_r.pdb / FableWin.pdb ?OnCreate@CTCAnimationComplex@@UAEXXZ, the CTCBase slot 4
 // override (vtable 0x012650A4 slot 4 = 0x0070B4D0). No vtable change (an override).
#ifndef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
 virtual void OnCreate();
#endif
#endif
protected:
 CAnimateThing* PAnimation;
#ifdef FABLE_RETAIL_CTCANIMATIONCOMPLEX_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
    virtual bool HasFrameUpdate() const;  // slot 8, 0x0070B600
#endif
public:
#endif
#ifdef FABLE_RETAIL_CTCANIMATIONCOMPLEX_VSLOTS3
// agentFAM05 (2026-11-11): retail virtual(s) this declaration lacks, declaration only (no layout change; the vtable exists). Slots from the TLC
// vtable (agentFAM03 proof, re-verified by agentFAM05); spellings from the Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
    virtual void OnFrameUpdate();  // slot 31, 0x0070B480
#endif
public:
#endif // FABLE_RETAIL_CTCANIMATIONCOMPLEX_VSLOTS3
#ifdef FABLE_RETAIL_CTCANIMATIONCOMPLEX_PEEKANIMATION_DECL
public:
    CAnimateThing const& PeekAnimation() const;
#endif
};
FABLE_STATIC_ASSERT_AT(43, sizeof(CTCAnimationComplex)==16);
#else
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCBase.h"
#include "engine/ETCInterfaceType.h"
class CAnimateThing;
#ifdef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
class C3DAnimationBlendState; class CCharString;
#endif
class CTCAnimationComplex : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCAnimationComplex(CThing &);
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCAnimationComplex();
    virtual void GetInterpolatedMeshAnim(C3DAnimationBlendState &, float) const;
    virtual void GetMeshAnims(C3DAnimationBlendState &, C3DAnimationBlendState &) const;
    virtual void OnCreate();
    virtual void OnFrameUpdate();
    virtual bool HasFrameUpdate() const;
#endif
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_ANIMATION; }
    CAnimateThing& GetAnimation();                           // 0x0070B460
#ifdef FABLE_RETAIL_CTCANIMATIONCOMPLEX_ANIMDURATION
    // p25E opt-in (row 0x008DBC80 NCreatureMode::CModeDragonFlying::FrameUpdate): Ego_r.pdb ?GetAnimIndex@CTCAnimationComplex@@QBEJXZ and
    // ?GetAnimDuration@CTCAnimationComplex@@QBEMJ@Z (public const), out of line in retail at 0x0070B490 / 0x0070B4A0 (reloc_bindings has
    // non-const QAE stand-in spellings). Declarations only; no layout change.
    long GetAnimIndex() const;                               // 0x0070B490
    float GetAnimDuration(long anim_index) const;            // 0x0070B4A0
#endif
#ifdef FABLE_RETAIL_CTCANIMATIONCOMPLEX_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCANIMATIONCOMPLEX
    virtual bool HasFrameUpdate() const;  // slot 8, 0x0070B600
#endif
public:
#endif
#ifdef FABLE_RETAIL_CTCANIMATIONCOMPLEX_PEEKANIMATION_DECL
public:
    CAnimateThing const& PeekAnimation() const;
#endif
};
#endif // FABLE_RETAIL_CTCANIMATIONCOMPLEX_FULL
#endif // FABLE_ENGINE_CTCANIMATIONCOMPLEX_H
