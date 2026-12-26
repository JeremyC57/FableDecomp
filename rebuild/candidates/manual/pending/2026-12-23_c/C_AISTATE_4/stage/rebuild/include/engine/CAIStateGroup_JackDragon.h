#ifndef FABLE_ENGINE_CAISTATEGROUP_JACKDRAGON_H
#define FABLE_ENGINE_CAISTATEGROUP_JACKDRAGON_H
#if defined(FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_MEMBERS_ONLY) && defined(FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON)
#error "FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_MEMBERS_ONLY cannot be combined with FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON (the full retail view)"
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_MEMBERS_ONLY
// Add-only per-TU opt-in (NF471, T3 nf303 0x008FD288 binder 0x009006DD, rulings r470d / R-NF436-2; the CBrainDef _DTOR_DECL_ONLY precedent,
// NF451): the retail class with its base (RTTI .?AVCAIStateGroup_JackDragon@@ : CAIStateGroupBase) and its Ego_r.pdb data members
// (struct_layouts_egor.tsv, packed, sizeof 0x140), WITHOUT the member functions, and with the destructor IMPLICIT: both PDBs flag
// ~CAIStateGroup_JackDragon `public virtual compiler-generated`, and retail 0x009006DD is that implicit destructor (the seven CIntelligentPointer
// members +0x44..+0x14, then jmp ~CAIStateGroupBase 0x008FD288). The full view below declares it (and StartFlying needs
// stlport/fable_containers.h, whose <new> adds /DEFAULTLIB:"libcp" to the object's .drectve; retail's objects never had it, r450a).
// Use it to name the class or run its destructor. Needs FABLE_RETAIL_CAISTATEGROUPBASE, FABLE_RETAIL_CINTELLIGENTPOINTER, FABLE_RETAIL_C3DVECTOR.
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
class CThing; class CThingCreatureBase; class CThingAICreature;
#pragma pack(push, 1)
class CAIStateGroup_JackDragon : public CAIStateGroupBase {
public:
    enum EDragonState { DRAGON_STATE_INTO_GROUND = 0 };                  // nested (both PDBs); enumerators: the full view below
private:
    CIntelligentPointer<CThingCreatureBase> PEnemy;                      // +0x14
    CIntelligentPointer<CThing> PLandedMarker;                           // +0x1c
    CIntelligentPointer<CThing> PHoverMarker1;                           // +0x24
    CIntelligentPointer<CThing> PHoverMarker2;                           // +0x2c
    CIntelligentPointer<CThing> PStrafeMarker1;                          // +0x34
    CIntelligentPointer<CThing> PStrafeMarker2;                          // +0x3c
    CIntelligentPointer<CThingAICreature> PInvisibleBodgeCreature;       // +0x44
    long          FrameOfLastSlam;                                       // +0x4c
    long          FrameWhenLastInRange;                                  // +0x50
    long          FrameWhenLanded;                                       // +0x54
    long          FramesInSnapRange;                                     // +0x58
    EDragonState  CurrentState;                                          // +0x5c
    long          GoLeft;                                                // +0x60
    bool          BattleTriggered;                                       // +0x64
    C3DVector     PreviousFlightPos;                                     // +0x65
    bool          IsRangeAttack;                                         // +0x71
    C3DVector     DragonPosOutOfGround1;                                 // +0x72
    C3DVector     DragonPosOutOfGround2;                                 // +0x7e
    C3DVector     DragonPosOutOfGround3Left;                             // +0x8a
    C3DVector     DragonPosOutOfGround3Right;                            // +0x96
    C3DVector     DragonPosOutOfGround4Left;                             // +0xa2
    C3DVector     DragonPosOutOfGround4Right;                            // +0xae
    C3DVector     DragonPosIntoGround1Left;                              // +0xba
    C3DVector     DragonPosIntoGround1Right;                             // +0xc6
    C3DVector     DragonPosIntoGround2Left;                              // +0xd2
    C3DVector     DragonPosIntoGround2Right;                             // +0xde
    C3DVector     DragonPosIntoGround3;                                  // +0xea
    C3DVector     DragonPosIntoStrafeLeft;                               // +0xf6
    C3DVector     DragonPosIntoStrafeRight;                              // +0x102
    C3DVector     DragonPosOutOfStrafeLeft;                              // +0x10e
    C3DVector     DragonPosOutOfStrafeRight;                             // +0x11a
    C3DVector     DragonPosStrafeFlameRight;                             // +0x126
    C3DVector     DragonPosStrafeFlameLeft;                              // +0x132
    unsigned char _pad_0x13e[0x2];                                       // +0x13e
};
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(2002, sizeof(CAIStateGroup_JackDragon) == 0x140);
#else // FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_MEMBERS_ONLY
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON
// Overlay opt-in (wf13, row 0x00951D60 IntoHover): RTTI .?AVCAIStateGroup_JackDragon@@ : CAIStateGroupBase (rtti_bases.tsv); members
// Ego_r.pdb struct_layouts_egor.tsv (packed, sizeof 0x140) with their real types; member functions and access from Ego_r.pdb
// egor_signatures.tsv (FableWin.pdb _fablewin_api.tsv agrees for StartFlying / IsStillRunnable). EDragonState is nested
// (?ChooseHoverOrStrafeState@CAIStateGroup_JackDragon@@AAE?AW4EDragonState@1@XZ); its enumerator names are in neither PDB, so
// they are DESCRIPTIVE, named after the Update 0x00952E80 switch (0 IntoGround, 1 UpdateGround, 2 IntoHover, 3 UpdateHover,
// 4 UpdateStrafe, 5 IntoGroundSwoop). Needs FABLE_RETAIL_CAISTATEGROUPBASE(+_MEMBERS), FABLE_RETAIL_CINTELLIGENTPOINTER,
// FABLE_RETAIL_C3DVECTOR and stlport/fable_containers.h / engine/CCountedPointer.h (StartFlying's parameter types).
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
class CThing; class CThingCreatureBase; class CThingAICreature; class CCreatureActionBase;
#pragma pack(push, 1)
class CAIStateGroup_JackDragon : public CAIStateGroupBase {
public:
    enum EDragonState {
        DRAGON_STATE_INTO_GROUND = 0,                        // descriptive
        DRAGON_STATE_GROUND = 1,                             // descriptive
        DRAGON_STATE_INTO_HOVER = 2,                         // descriptive
        DRAGON_STATE_HOVER = 3,                              // descriptive
        DRAGON_STATE_STRAFE = 4,                             // descriptive
        DRAGON_STATE_INTO_GROUND_SWOOP = 5                   // descriptive
    };
#ifndef FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x00900647), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_JackDragon();                              // ??0CAIStateGroup_JackDragon@@QAE@XZ
    virtual ~CAIStateGroup_JackDragon();                     // ??1CAIStateGroup_JackDragon@@UAE@XZ
#endif
    virtual void OnActivate();                               // ?OnActivate@CAIStateGroup_JackDragon@@UAEXXZ 0x009500E0
    virtual void Cleanup();                                  // ?Cleanup@CAIStateGroup_JackDragon@@UAEXXZ
protected:
    virtual bool IsRunnable();                               // ?IsRunnable@CAIStateGroup_JackDragon@@MAE_NXZ
    virtual void Update();                                   // ?Update@CAIStateGroup_JackDragon@@MAEXXZ 0x00952E80
private:
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_CREATEIBC_PASS26
    // Both original PDBs: private CreateIBC; original02be4250/native0094fc00.
    void CreateIBC();
#endif
    void ResetTimers();                                      // 0x0094F9E0
    bool IsStillRunnable();                                  // 0x0094FDF0 ?IsStillRunnable@CAIStateGroup_JackDragon@@AAE_NXZ
    EDragonState ChooseHoverOrStrafeState();                 // 0x0094FFF0
    bool FindHitEvent();                                     // 0x00950B20
    void SetHeadTurning(bool);                               // 0x00950BB0
    void StartFlying(CThingCreatureBase& creature, std::vector<C3DVector>& route, C3DVector& previous_pos,
                     CCountedPointer<CCreatureActionBase> action);   // 0x00950C30
    void FlyOutOfGround();                                   // 0x00951B20
    void IntoHover();                                        // 0x00951D60
#ifdef FABLE_RETAIL_JACKDRAGON_HOVER_PASS27
    bool IsTargetOnATower();
    void StayIdleAndTurnToFace(float time,const C3DVector& facing);
#endif
    void UpdateHover();                                      // 0x00951FB0
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_UPDATESTRAFE_PASS26
    // Ego_r 0x00975840, FableWin 0x02BE27B0 and retail Update's direct call.
    void UpdateStrafe();                                     // 0x00950CF0
    EDragonState ChooseIntoGroundState();                    // 0x00950A30
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_UPDATEGROUND
    // Nested opt-in (acctB chunk 2009, row 0x00952890 UpdateGround): Ego_r.pdb / FableWin.pdb names, private (AAE); retail addresses
    // follow the Ego_r donor order (StayIdle 0x009747F0 / WaitForAnimLoop / UpdateGround 0x00977280 = retail 0x0094FE30 / 0x00950950 /
    // 0x00952890).
    void StayIdle(float time);                               // 0x0094FE30
    void WaitForAnimLoop(float time);                        // 0x00950950
    void UpdateGround();                                     // 0x00952890
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_INTOGROUND
    // Nested opt-in (acctB chunk 2017, row 0x00951430 IntoGroundSwoop): Ego_r.pdb ?IntoGroundSwoop@CAIStateGroup_JackDragon@@AAEXXZ,
    // private (donor 0x00975F70 = retail 0x00951430). ChooseHoverOrStrafeState / StartFlying are declared above.
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_INTOGROUND_PASS27
    void IntoGround();
#endif
    void IntoGroundSwoop();                                  // 0x00951430
#endif
    CIntelligentPointer<CThingCreatureBase> PEnemy;          // +0x14
    CIntelligentPointer<CThing> PLandedMarker;               // +0x1c
    CIntelligentPointer<CThing> PHoverMarker1;               // +0x24
    CIntelligentPointer<CThing> PHoverMarker2;               // +0x2c
    CIntelligentPointer<CThing> PStrafeMarker1;              // +0x34
    CIntelligentPointer<CThing> PStrafeMarker2;              // +0x3c
    CIntelligentPointer<CThingAICreature> PInvisibleBodgeCreature;   // +0x44
    long          FrameOfLastSlam;                           // +0x4c
    long          FrameWhenLastInRange;                      // +0x50
    long          FrameWhenLanded;                           // +0x54
    long          FramesInSnapRange;                         // +0x58
    EDragonState  CurrentState;                              // +0x5c
    long          GoLeft;                                    // +0x60
    bool          BattleTriggered;                           // +0x64
    C3DVector     PreviousFlightPos;                         // +0x65
    bool          IsRangeAttack;                             // +0x71
    C3DVector     DragonPosOutOfGround1;                     // +0x72
    C3DVector     DragonPosOutOfGround2;                     // +0x7e
    C3DVector     DragonPosOutOfGround3Left;                 // +0x8a
    C3DVector     DragonPosOutOfGround3Right;                // +0x96
    C3DVector     DragonPosOutOfGround4Left;                 // +0xa2
    C3DVector     DragonPosOutOfGround4Right;                // +0xae
    C3DVector     DragonPosIntoGround1Left;                  // +0xba
    C3DVector     DragonPosIntoGround1Right;                 // +0xc6
    C3DVector     DragonPosIntoGround2Left;                  // +0xd2
    C3DVector     DragonPosIntoGround2Right;                 // +0xde
    C3DVector     DragonPosIntoGround3;                      // +0xea
    C3DVector     DragonPosIntoStrafeLeft;                   // +0xf6
    C3DVector     DragonPosIntoStrafeRight;                  // +0x102
    C3DVector     DragonPosOutOfStrafeLeft;                  // +0x10e
    C3DVector     DragonPosOutOfStrafeRight;                 // +0x11a
    C3DVector     DragonPosStrafeFlameRight;                 // +0x126
    C3DVector     DragonPosStrafeFlameLeft;                  // +0x132
    unsigned char _pad_0x13e[0x2];                           // +0x13e
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_RTTI_DECLS
    // Opt-in (NF324, 2026-11-24): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base chain declares (clang override probe, made-up-name control fails): no new slot.
    // 0x009006BE: ?IsTimingCritical@CAIStateGroup_JackDragon@@UBE_NXZ (FableWin.pdb)
public:
    virtual bool IsTimingCritical() const;
private:
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x0090269C CAIStateGroup_JackDragon::Alloc): the static factory
    // ?Alloc@CAIStateGroup_JackDragon@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no layout change.
public:
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};
#pragma pack(pop)
FABLE_STATIC_ASSERT_AT(95, sizeof(CAIStateGroup_JackDragon) == 0x140);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CAIStateGroup_JackDragon = 0x140.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
#ifdef FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
class CCharString; class CAIStateGroupBase;
#endif
struct CAIStateGroup_JackDragon {
#ifdef FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
static CCharString FABLE_FASTCALL GetName(); static CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _base_0x04[0x10];                          // +0x04 flattened base-class subobject(s)
    unsigned char PEnemy[0x8];                               // +0x14 CIntelligentPointer<CThingCreatureBase>
    unsigned char PLandedMarker[0x8];                        // +0x1c CIntelligentPointer<CThing>
    unsigned char PHoverMarker1[0x8];                        // +0x24 CIntelligentPointer<CThing>
    unsigned char PHoverMarker2[0x8];                        // +0x2c CIntelligentPointer<CThing>
    unsigned char PStrafeMarker1[0x8];                       // +0x34 CIntelligentPointer<CThing>
    unsigned char PStrafeMarker2[0x8];                       // +0x3c CIntelligentPointer<CThing>
    unsigned char PInvisibleBodgeCreature[0x8];              // +0x44 CIntelligentPointer<CThingAICreature>
    long          FrameOfLastSlam;                           // +0x4c
    long          FrameWhenLastInRange;                      // +0x50
    long          FrameWhenLanded;                           // +0x54
    long          FramesInSnapRange;                         // +0x58
    unsigned char CurrentState[0x4];                         // +0x5c EDragonState
    long          GoLeft;                                    // +0x60
    bool          BattleTriggered;                           // +0x64
    float         PreviousFlightPos_X;                       // +0x65 C3DVector::X
    float         PreviousFlightPos_Y;                       // +0x69 C3DVector::Y
    float         PreviousFlightPos_Z;                       // +0x6d C3DVector::Z
    bool          IsRangeAttack;                             // +0x71
    float         DragonPosOutOfGround1_X;                   // +0x72 C3DVector::X
    float         DragonPosOutOfGround1_Y;                   // +0x76 C3DVector::Y
    float         DragonPosOutOfGround1_Z;                   // +0x7a C3DVector::Z
    float         DragonPosOutOfGround2_X;                   // +0x7e C3DVector::X
    float         DragonPosOutOfGround2_Y;                   // +0x82 C3DVector::Y
    float         DragonPosOutOfGround2_Z;                   // +0x86 C3DVector::Z
    float         DragonPosOutOfGround3Left_X;               // +0x8a C3DVector::X
    float         DragonPosOutOfGround3Left_Y;               // +0x8e C3DVector::Y
    float         DragonPosOutOfGround3Left_Z;               // +0x92 C3DVector::Z
    float         DragonPosOutOfGround3Right_X;              // +0x96 C3DVector::X
    float         DragonPosOutOfGround3Right_Y;              // +0x9a C3DVector::Y
    float         DragonPosOutOfGround3Right_Z;              // +0x9e C3DVector::Z
    float         DragonPosOutOfGround4Left_X;               // +0xa2 C3DVector::X
    float         DragonPosOutOfGround4Left_Y;               // +0xa6 C3DVector::Y
    float         DragonPosOutOfGround4Left_Z;               // +0xaa C3DVector::Z
    float         DragonPosOutOfGround4Right_X;              // +0xae C3DVector::X
    float         DragonPosOutOfGround4Right_Y;              // +0xb2 C3DVector::Y
    float         DragonPosOutOfGround4Right_Z;              // +0xb6 C3DVector::Z
    float         DragonPosIntoGround1Left_X;                // +0xba C3DVector::X
    float         DragonPosIntoGround1Left_Y;                // +0xbe C3DVector::Y
    float         DragonPosIntoGround1Left_Z;                // +0xc2 C3DVector::Z
    float         DragonPosIntoGround1Right_X;               // +0xc6 C3DVector::X
    float         DragonPosIntoGround1Right_Y;               // +0xca C3DVector::Y
    float         DragonPosIntoGround1Right_Z;               // +0xce C3DVector::Z
    float         DragonPosIntoGround2Left_X;                // +0xd2 C3DVector::X
    float         DragonPosIntoGround2Left_Y;                // +0xd6 C3DVector::Y
    float         DragonPosIntoGround2Left_Z;                // +0xda C3DVector::Z
    float         DragonPosIntoGround2Right_X;               // +0xde C3DVector::X
    float         DragonPosIntoGround2Right_Y;               // +0xe2 C3DVector::Y
    float         DragonPosIntoGround2Right_Z;               // +0xe6 C3DVector::Z
    float         DragonPosIntoGround3_X;                    // +0xea C3DVector::X
    float         DragonPosIntoGround3_Y;                    // +0xee C3DVector::Y
    float         DragonPosIntoGround3_Z;                    // +0xf2 C3DVector::Z
    float         DragonPosIntoStrafeLeft_X;                 // +0xf6 C3DVector::X
    float         DragonPosIntoStrafeLeft_Y;                 // +0xfa C3DVector::Y
    float         DragonPosIntoStrafeLeft_Z;                 // +0xfe C3DVector::Z
    float         DragonPosIntoStrafeRight_X;                // +0x102 C3DVector::X
    float         DragonPosIntoStrafeRight_Y;                // +0x106 C3DVector::Y
    float         DragonPosIntoStrafeRight_Z;                // +0x10a C3DVector::Z
    float         DragonPosOutOfStrafeLeft_X;                // +0x10e C3DVector::X
    float         DragonPosOutOfStrafeLeft_Y;                // +0x112 C3DVector::Y
    float         DragonPosOutOfStrafeLeft_Z;                // +0x116 C3DVector::Z
    float         DragonPosOutOfStrafeRight_X;               // +0x11a C3DVector::X
    float         DragonPosOutOfStrafeRight_Y;               // +0x11e C3DVector::Y
    float         DragonPosOutOfStrafeRight_Z;               // +0x122 C3DVector::Z
    float         DragonPosStrafeFlameRight_X;               // +0x126 C3DVector::X
    float         DragonPosStrafeFlameRight_Y;               // +0x12a C3DVector::Y
    float         DragonPosStrafeFlameRight_Z;               // +0x12e C3DVector::Z
    unsigned char DragonPosStrafeFlameLeft[0xe];             // +0x132 C3DVector
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(179, sizeof(CAIStateGroup_JackDragon) == 0x140);
FABLE_STATIC_ASSERT_AT(180, offsetof(CAIStateGroup_JackDragon, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(181, offsetof(CAIStateGroup_JackDragon, PEnemy) == 0x14);
FABLE_STATIC_ASSERT_AT(182, offsetof(CAIStateGroup_JackDragon, PLandedMarker) == 0x1c);
FABLE_STATIC_ASSERT_AT(183, offsetof(CAIStateGroup_JackDragon, PHoverMarker1) == 0x24);
FABLE_STATIC_ASSERT_AT(184, offsetof(CAIStateGroup_JackDragon, PHoverMarker2) == 0x2c);
FABLE_STATIC_ASSERT_AT(185, offsetof(CAIStateGroup_JackDragon, PStrafeMarker1) == 0x34);
FABLE_STATIC_ASSERT_AT(186, offsetof(CAIStateGroup_JackDragon, PStrafeMarker2) == 0x3c);
FABLE_STATIC_ASSERT_AT(187, offsetof(CAIStateGroup_JackDragon, PInvisibleBodgeCreature) == 0x44);
FABLE_STATIC_ASSERT_AT(188, offsetof(CAIStateGroup_JackDragon, FrameOfLastSlam) == 0x4c);
FABLE_STATIC_ASSERT_AT(189, offsetof(CAIStateGroup_JackDragon, FrameWhenLastInRange) == 0x50);
FABLE_STATIC_ASSERT_AT(190, offsetof(CAIStateGroup_JackDragon, FrameWhenLanded) == 0x54);
FABLE_STATIC_ASSERT_AT(191, offsetof(CAIStateGroup_JackDragon, FramesInSnapRange) == 0x58);
FABLE_STATIC_ASSERT_AT(192, offsetof(CAIStateGroup_JackDragon, CurrentState) == 0x5c);
FABLE_STATIC_ASSERT_AT(193, offsetof(CAIStateGroup_JackDragon, GoLeft) == 0x60);
FABLE_STATIC_ASSERT_AT(194, offsetof(CAIStateGroup_JackDragon, BattleTriggered) == 0x64);
FABLE_STATIC_ASSERT_AT(195, offsetof(CAIStateGroup_JackDragon, PreviousFlightPos_X) == 0x65);
FABLE_STATIC_ASSERT_AT(196, offsetof(CAIStateGroup_JackDragon, PreviousFlightPos_Y) == 0x69);
FABLE_STATIC_ASSERT_AT(197, offsetof(CAIStateGroup_JackDragon, PreviousFlightPos_Z) == 0x6d);
FABLE_STATIC_ASSERT_AT(198, offsetof(CAIStateGroup_JackDragon, IsRangeAttack) == 0x71);
FABLE_STATIC_ASSERT_AT(199, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround1_X) == 0x72);
FABLE_STATIC_ASSERT_AT(200, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround1_Y) == 0x76);
FABLE_STATIC_ASSERT_AT(201, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround1_Z) == 0x7a);
FABLE_STATIC_ASSERT_AT(202, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround2_X) == 0x7e);
FABLE_STATIC_ASSERT_AT(203, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround2_Y) == 0x82);
FABLE_STATIC_ASSERT_AT(204, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround2_Z) == 0x86);
FABLE_STATIC_ASSERT_AT(205, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround3Left_X) == 0x8a);
FABLE_STATIC_ASSERT_AT(206, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround3Left_Y) == 0x8e);
FABLE_STATIC_ASSERT_AT(207, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround3Left_Z) == 0x92);
FABLE_STATIC_ASSERT_AT(208, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround3Right_X) == 0x96);
FABLE_STATIC_ASSERT_AT(209, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround3Right_Y) == 0x9a);
FABLE_STATIC_ASSERT_AT(210, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround3Right_Z) == 0x9e);
FABLE_STATIC_ASSERT_AT(211, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround4Left_X) == 0xa2);
FABLE_STATIC_ASSERT_AT(212, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround4Left_Y) == 0xa6);
FABLE_STATIC_ASSERT_AT(213, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround4Left_Z) == 0xaa);
FABLE_STATIC_ASSERT_AT(214, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround4Right_X) == 0xae);
FABLE_STATIC_ASSERT_AT(215, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround4Right_Y) == 0xb2);
FABLE_STATIC_ASSERT_AT(216, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfGround4Right_Z) == 0xb6);
FABLE_STATIC_ASSERT_AT(217, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround1Left_X) == 0xba);
FABLE_STATIC_ASSERT_AT(218, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround1Left_Y) == 0xbe);
FABLE_STATIC_ASSERT_AT(219, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround1Left_Z) == 0xc2);
FABLE_STATIC_ASSERT_AT(220, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround1Right_X) == 0xc6);
FABLE_STATIC_ASSERT_AT(221, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround1Right_Y) == 0xca);
FABLE_STATIC_ASSERT_AT(222, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround1Right_Z) == 0xce);
FABLE_STATIC_ASSERT_AT(223, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround2Left_X) == 0xd2);
FABLE_STATIC_ASSERT_AT(224, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround2Left_Y) == 0xd6);
FABLE_STATIC_ASSERT_AT(225, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround2Left_Z) == 0xda);
FABLE_STATIC_ASSERT_AT(226, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround2Right_X) == 0xde);
FABLE_STATIC_ASSERT_AT(227, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround2Right_Y) == 0xe2);
FABLE_STATIC_ASSERT_AT(228, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround2Right_Z) == 0xe6);
FABLE_STATIC_ASSERT_AT(229, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround3_X) == 0xea);
FABLE_STATIC_ASSERT_AT(230, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround3_Y) == 0xee);
FABLE_STATIC_ASSERT_AT(231, offsetof(CAIStateGroup_JackDragon, DragonPosIntoGround3_Z) == 0xf2);
FABLE_STATIC_ASSERT_AT(232, offsetof(CAIStateGroup_JackDragon, DragonPosIntoStrafeLeft_X) == 0xf6);
FABLE_STATIC_ASSERT_AT(233, offsetof(CAIStateGroup_JackDragon, DragonPosIntoStrafeLeft_Y) == 0xfa);
FABLE_STATIC_ASSERT_AT(234, offsetof(CAIStateGroup_JackDragon, DragonPosIntoStrafeLeft_Z) == 0xfe);
FABLE_STATIC_ASSERT_AT(235, offsetof(CAIStateGroup_JackDragon, DragonPosIntoStrafeRight_X) == 0x102);
FABLE_STATIC_ASSERT_AT(236, offsetof(CAIStateGroup_JackDragon, DragonPosIntoStrafeRight_Y) == 0x106);
FABLE_STATIC_ASSERT_AT(237, offsetof(CAIStateGroup_JackDragon, DragonPosIntoStrafeRight_Z) == 0x10a);
FABLE_STATIC_ASSERT_AT(238, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfStrafeLeft_X) == 0x10e);
FABLE_STATIC_ASSERT_AT(239, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfStrafeLeft_Y) == 0x112);
FABLE_STATIC_ASSERT_AT(240, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfStrafeLeft_Z) == 0x116);
FABLE_STATIC_ASSERT_AT(241, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfStrafeRight_X) == 0x11a);
FABLE_STATIC_ASSERT_AT(242, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfStrafeRight_Y) == 0x11e);
FABLE_STATIC_ASSERT_AT(243, offsetof(CAIStateGroup_JackDragon, DragonPosOutOfStrafeRight_Z) == 0x122);
FABLE_STATIC_ASSERT_AT(244, offsetof(CAIStateGroup_JackDragon, DragonPosStrafeFlameRight_X) == 0x126);
FABLE_STATIC_ASSERT_AT(245, offsetof(CAIStateGroup_JackDragon, DragonPosStrafeFlameRight_Y) == 0x12a);
FABLE_STATIC_ASSERT_AT(246, offsetof(CAIStateGroup_JackDragon, DragonPosStrafeFlameRight_Z) == 0x12e);
FABLE_STATIC_ASSERT_AT(247, offsetof(CAIStateGroup_JackDragon, DragonPosStrafeFlameLeft) == 0x132);

#endif // FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON || _B || _B2
#endif // FABLE_RETAIL_CAISTATEGROUP_JACKDRAGON_MEMBERS_ONLY
#endif // FABLE_ENGINE_CAISTATEGROUP_JACKDRAGON_H
