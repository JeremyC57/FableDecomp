#ifndef FABLE_ENGINE_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWN_H
#define FABLE_ENGINE_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWN_H
#ifdef FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWN
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "fable_string.h"
#include "engine/CCombatActionBase.h"
#include "engine/CSoundPair.h"
class CCreatureActionBase;
class CThing;
class CThingCreatureBase;
// CCombatAction_GenericStrikeResponseKnockdown: functions and access from the class records of Ego_r.pdb and FableWin.pdb, slots from Fable.exe's class table 0x01277344 (81 slots; the other slots are those of CCombatActionBase).
// Size 0x13C: Clone 0x00868400 allocates it. The base has 0x12C bytes in Ego_r.pdb and 0x114 in Fable.exe, so the members stand 0x18 lower here.
class CCombatAction_GenericStrikeResponseKnockdown : public CCombatActionBase {
private:
    virtual CCreatureActionBase* Clone() const;                                  // 11 0x00868400
public:
    virtual void Initialise();                                                   // 12 0x008664F0
    virtual long GetAnimationTransitionInTime() const;                           //  8 0x00868300
    virtual void FinishAction();                                                 //  4 0x00867B40
    CCombatAction_GenericStrikeResponseKnockdown(CThingCreatureBase&, const CThing*, const CCharString&); // 0x00867A70
    CCombatAction_GenericStrikeResponseKnockdown(CThingCreatureBase&, const CThing*, const C3DVector&, const C3DVector&); // 0x008679C0
    virtual void FrameUpdate();                                                  // 56 0x00865B20
    virtual bool IsToAlignWithGroundNormal() const;                              // 72 0x00868310
    virtual bool IsToEvadeAllHits() const;                                       // 45 0x00865B10
    virtual bool IsToUseRotationInAnimation() const;                             // 71 0x00868320
    virtual bool IsToCauseRecoil() const;                                        // 46 0x00865E10
    // Both PDBs mark the destructor and the copy constructor as the compiler's. Slot 0: 0x00868350.
private:
    CCharString AnimName;                                                    // +0x114
    CIntelligentPointer<const CThing> PThingThatHit;                         // +0x118
    C3DVector PointOfHit;                                                    // +0x120
    bool GotPointOfHit;                                                      // +0x12c
    C3DVector DirectionOfHit;                                                // +0x12d (byte-packed)
    bool GotDirectionOfHit;                                                  // +0x139
    bool FlipFacing;                                                         // +0x13a
};
FABLE_STATIC_ASSERT(sizeof(CCombatAction_GenericStrikeResponseKnockdown) == 0x13C);
#else
#ifdef FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN
// Retail opt-in (Codex pass 11 consolidation 2): the retail CCombatAction_GenericStrikeResponseKnockdown model (row 0x00667450 CThingCreatureBase::ReactToGenericStrike); see below.
#include "engine/CCombatActionBase.h"
// Original TPI0x3bfda, complete native13c; DirectionOfHit is unaligned original C3DVector.
class CCombatAction_GenericStrikeResponseKnockdown : public CCombatActionBase {
public:
    CCombatAction_GenericStrikeResponseKnockdown(CThingCreatureBase&,const CThing*,const C3DVector&,const C3DVector&);
#ifdef FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_PASS30
    CCombatAction_GenericStrikeResponseKnockdown(CThingCreatureBase&,const CThing*,const CCharString&);  // 0x00867A70
#endif
#if defined(FABLE_RETAIL_KNOCKDOWN_INITIALISE_PASS28) || defined(FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_KNOCKDOWN_VTABLE)
    virtual void Initialise();
#endif
#ifndef FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN_IMPLICIT_DTOR
    virtual ~CCombatAction_GenericStrikeResponseKnockdown();
#endif
#ifdef FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN_FINISHACTION
    // Retail opt-in (wf9, row 0x00867B40): Ego_r.pdb ?FinishAction@CCombatAction_GenericStrikeResponseKnockdown@@UAEXXZ (public virtual
    // override; vtable 0x01277344 slot 4). Declaration only: an override, no new slot, no layout change.
    virtual void FinishAction();                                         // 0x00867B40
#endif
private: virtual CCreatureActionBase* Clone() const;
private:
#ifdef FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN_IMPLICIT_DTOR
    // Retail opt-in (wf12, row 0x007AF490 CTCBoss::KillHelpers): the destructor is the implicit inline one (retail destroys the
    // temporary with ~CBaseIntelligentPointer 0x00A01C10 on PThingThatHit +0x118, ~CCharString 0x0099EAE0 on AnimName +0x114,
    // then ~CCombatActionBase 0x0062E900), so the two members carry their real types (Ego_r.pdb TPI 0x3bfda).
    CCharString AnimName;
    CIntelligentPointer<const CThing> PThingThatHit;
#ifdef FABLE_RETAIL_KNOCKDOWN_INITIALISE_PASS28
    C3DVector PointOfHit;
#else
    unsigned char PointOfHit[12];
#endif
#else
    unsigned char AnimName[4],PThingThatHit[8],PointOfHit[12];
#endif
    bool GotPointOfHit;
#ifdef FABLE_RETAIL_KNOCKDOWN_INITIALISE_PASS28
    C3DVector DirectionOfHit;
#else
    unsigned char DirectionOfHit[12];
#endif
    bool GotDirectionOfHit,FlipFacing;
#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWN_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x00865B10: ?IsToEvadeAllHits@CCombatAction_GenericStrikeResponseKnockdown@@UBE_NXZ (Ego_r.pdb + FableWin.pdb)
public:
    virtual bool IsToEvadeAllHits() const;
    // 0x00865E10: ?IsToCauseRecoil@CCombatAction_GenericStrikeResponseKnockdown@@UBE_NXZ (Ego_r.pdb + FableWin.pdb)
    virtual bool IsToCauseRecoil() const;
    // 0x00868300: ?GetAnimationTransitionInTime@CCombatAction_GenericStrikeResponseKnockdown@@UBEJXZ (FableWin.pdb)
    virtual long GetAnimationTransitionInTime() const;
#ifdef FABLE_RETAIL_INTERRUPTABLE_AUTOTURN_KNOCKDOWN_VTABLE
    virtual void FrameUpdate();
    virtual bool IsToUseRotationInAnimation() const;
    virtual bool IsToAlignWithGroundNormal() const;
#endif
private:
#endif
};
FABLE_STATIC_ASSERT_AT(34, sizeof(CCombatAction_GenericStrikeResponseKnockdown)==0x13c);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CCombatAction_GenericStrikeResponseKnockdown = 0x154.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CCombatAction_GenericStrikeResponseKnockdown = 0x13c.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CCharStringData;

#ifdef FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWN_VIRTUAL_MODEL
// Opt-in (NF427, 2026-11-25; generator NF322 genmodel.py as run by NF329, NF325 style): the polymorphic retail class, declarations only (no bodies, no layout change). Retail vftable
// 0x01277344 (RTTI .?AVCCombatAction_GenericStrikeResponseKnockdown@@ : CCombatActionBase), 81 slots; the declared slots are this class's overrides (RTTI-port labels name CCombatAction_GenericStrikeResponseKnockdown); every other slot stays the base's.
// Members: the flat model's lines below, same offsets (asserts). Slot order checked against retail by an emitted-vftable probe (NF427 NOTES).
// Needs (defined by the including row, above its first #include): FABLE_RETAIL_BASE_OBJECT, FABLE_RETAIL_DEF_CLASS_BASE, FABLE_RETAIL_CCREATUREACTIONBASE, FABLE_RETAIL_KRAKEN_ROAR.
class CSoundPair;
class CAnimationEntry;
#include "engine/CCombatActionBase.h"
class CCreatureActionBase;
#pragma pack(push, 1)
class CCombatAction_GenericStrikeResponseKnockdown : public CCombatActionBase {
public:
    virtual void FinishAction();                                          // slot 4 0x00867B40 ?FinishAction@CCombatAction_GenericStrikeResponseKnockdown@@UAEXXZ
    virtual long GetAnimationTransitionInTime() const;                    // slot 8 0x00868300 ?GetAnimationTransitionInTime@CCombatAction_GenericStrikeResponseKnockdown@@UBEJXZ
private:
    virtual CCreatureActionBase* Clone() const;                           // slot 11 0x00868400 ?Clone@CCombatAction_GenericStrikeResponseKnockdown@@EBEPAVCCreatureActionBase@@XZ
public:
    virtual void Initialise();                                            // slot 12 0x008664F0 ?Initialise@CCombatAction_GenericStrikeResponseKnockdown@@UAEXXZ
    virtual bool IsToEvadeAllHits() const;                                // slot 45 0x00865B10 ?IsToEvadeAllHits@CCombatAction_GenericStrikeResponseKnockdown@@UBE_NXZ
    virtual bool IsToCauseRecoil() const;                                 // slot 46 0x00865E10 ?IsToCauseRecoil@CCombatAction_GenericStrikeResponseKnockdown@@UBE_NXZ
    virtual void FrameUpdate();                                           // slot 56 0x00865B20 ?FrameUpdate@CCombatAction_GenericStrikeResponseKnockdown@@UAEXXZ
    virtual bool IsToUseRotationInAnimation() const;                      // slot 71 0x00868320 ?IsToUseRotationInAnimation@CCombatAction_GenericStrikeResponseKnockdown@@UBE_NXZ
    virtual bool IsToAlignWithGroundNormal() const;                       // slot 72 0x00868310 ?IsToAlignWithGroundNormal@CCombatAction_GenericStrikeResponseKnockdown@@UBE_NXZ
public:
    CCharStringData* AnimName_PStringData;                   // +0x114 CCharString::PStringData
    unsigned char    PThingThatHit[0x8];                     // +0x118 CIntelligentPointer<CThing_const_>
    float            PointOfHit_X;                           // +0x120 C3DVector::X
    float            PointOfHit_Y;                           // +0x124 C3DVector::Y
    float            PointOfHit_Z;                           // +0x128 C3DVector::Z
    bool             GotPointOfHit;                          // +0x12c
    float            DirectionOfHit_X;                       // +0x12d C3DVector::X
    float            DirectionOfHit_Y;                       // +0x131 C3DVector::Y
    float            DirectionOfHit_Z;                       // +0x135 C3DVector::Z
    bool             GotDirectionOfHit;                      // +0x139
    bool             FlipFacing;                             // +0x13a
    unsigned char    _pad_0x13b[0x1];                        // +0x13b
};
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(109, sizeof(CCombatAction_GenericStrikeResponseKnockdown) == 0x13c);
FABLE_STATIC_ASSERT_AT(110, offsetof(CCombatAction_GenericStrikeResponseKnockdown, AnimName_PStringData) == 0x114);
FABLE_STATIC_ASSERT_AT(111, offsetof(CCombatAction_GenericStrikeResponseKnockdown, PThingThatHit) == 0x118);
FABLE_STATIC_ASSERT_AT(112, offsetof(CCombatAction_GenericStrikeResponseKnockdown, PointOfHit_X) == 0x120);
FABLE_STATIC_ASSERT_AT(113, offsetof(CCombatAction_GenericStrikeResponseKnockdown, PointOfHit_Y) == 0x124);
FABLE_STATIC_ASSERT_AT(114, offsetof(CCombatAction_GenericStrikeResponseKnockdown, PointOfHit_Z) == 0x128);
FABLE_STATIC_ASSERT_AT(115, offsetof(CCombatAction_GenericStrikeResponseKnockdown, GotPointOfHit) == 0x12c);
FABLE_STATIC_ASSERT_AT(116, offsetof(CCombatAction_GenericStrikeResponseKnockdown, DirectionOfHit_X) == 0x12d);
FABLE_STATIC_ASSERT_AT(117, offsetof(CCombatAction_GenericStrikeResponseKnockdown, DirectionOfHit_Y) == 0x131);
FABLE_STATIC_ASSERT_AT(118, offsetof(CCombatAction_GenericStrikeResponseKnockdown, DirectionOfHit_Z) == 0x135);
FABLE_STATIC_ASSERT_AT(119, offsetof(CCombatAction_GenericStrikeResponseKnockdown, GotDirectionOfHit) == 0x139);
FABLE_STATIC_ASSERT_AT(120, offsetof(CCombatAction_GenericStrikeResponseKnockdown, FlipFacing) == 0x13a);
FABLE_STATIC_ASSERT_AT(121, offsetof(CCombatAction_GenericStrikeResponseKnockdown, _pad_0x13b) == 0x13b);
#else
#pragma pack(push, 1)
class CCombatAction_GenericStrikeResponseKnockdown {
public:
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char    _base_0x04[0x80];                       // +0x04 flattened base-class subobject(s)
    unsigned char    _pad_0x84[0x24];                        // +0x84
    unsigned char    _pad_0xa8[0x14];                        // +0xa8
    unsigned char    _pad_0xbc[0x4];                         // +0xbc
    unsigned char    _pad_0xc0[0x21];                        // +0xc0
    unsigned char    _pad_0xe1[0x3];                         // +0xe1
    unsigned char    _pad_0xe4[0x6];                         // +0xe4
    unsigned char    _pad_0xea[0x2];                         // +0xea
    unsigned char    _pad_0xec[0x4];                         // +0xec
    unsigned char    _pad_0xf0[0xc];                         // +0xf0
    unsigned char    _pad_0xfc[0x18];                        // +0xfc
    CCharStringData* AnimName_PStringData;                   // +0x114 CCharString::PStringData
    unsigned char    PThingThatHit[0x8];                     // +0x118 CIntelligentPointer<CThing_const_>
    float            PointOfHit_X;                           // +0x120 C3DVector::X
    float            PointOfHit_Y;                           // +0x124 C3DVector::Y
    float            PointOfHit_Z;                           // +0x128 C3DVector::Z
    bool             GotPointOfHit;                          // +0x12c
    float            DirectionOfHit_X;                       // +0x12d C3DVector::X
    float            DirectionOfHit_Y;                       // +0x131 C3DVector::Y
    float            DirectionOfHit_Z;                       // +0x135 C3DVector::Z
    bool             GotDirectionOfHit;                      // +0x139
    bool             FlipFacing;                             // +0x13a
    unsigned char    _pad_0x13b[0x1];                        // +0x13b
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(77, sizeof(CCombatAction_GenericStrikeResponseKnockdown) == 0x13c);
FABLE_STATIC_ASSERT_AT(78, offsetof(CCombatAction_GenericStrikeResponseKnockdown, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(79, offsetof(CCombatAction_GenericStrikeResponseKnockdown, AnimName_PStringData) == 0x114);
FABLE_STATIC_ASSERT_AT(80, offsetof(CCombatAction_GenericStrikeResponseKnockdown, PThingThatHit) == 0x118);
FABLE_STATIC_ASSERT_AT(81, offsetof(CCombatAction_GenericStrikeResponseKnockdown, PointOfHit_X) == 0x120);
FABLE_STATIC_ASSERT_AT(82, offsetof(CCombatAction_GenericStrikeResponseKnockdown, PointOfHit_Y) == 0x124);
FABLE_STATIC_ASSERT_AT(83, offsetof(CCombatAction_GenericStrikeResponseKnockdown, PointOfHit_Z) == 0x128);
FABLE_STATIC_ASSERT_AT(84, offsetof(CCombatAction_GenericStrikeResponseKnockdown, GotPointOfHit) == 0x12c);
FABLE_STATIC_ASSERT_AT(85, offsetof(CCombatAction_GenericStrikeResponseKnockdown, DirectionOfHit_X) == 0x12d);
FABLE_STATIC_ASSERT_AT(86, offsetof(CCombatAction_GenericStrikeResponseKnockdown, DirectionOfHit_Y) == 0x131);
FABLE_STATIC_ASSERT_AT(87, offsetof(CCombatAction_GenericStrikeResponseKnockdown, DirectionOfHit_Z) == 0x135);
FABLE_STATIC_ASSERT_AT(88, offsetof(CCombatAction_GenericStrikeResponseKnockdown, GotDirectionOfHit) == 0x139);
FABLE_STATIC_ASSERT_AT(89, offsetof(CCombatAction_GenericStrikeResponseKnockdown, FlipFacing) == 0x13a);
#endif // FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWN_VIRTUAL_MODEL

#endif // FABLE_RETAIL_CCOMBATACTIONGENERICSTRIKERESPONSEKNOCKDOWN
#endif // FABLE_RETAIL_VT_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWN
#endif // FABLE_ENGINE_CCOMBATACTION_GENERICSTRIKERESPONSEKNOCKDOWN_H
