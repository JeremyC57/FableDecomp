#ifndef FABLE_ENGINE_CAISTATEGROUP_SCORPIONKING_H
#define FABLE_ENGINE_CAISTATEGROUP_SCORPIONKING_H
#ifdef FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING
// Retail opt-in (chunk 2034, row 0x0097BDA0 CAIStateGroup_ScorpionKing::UpdateCombat): the polymorphic retail class. RTTI
// .?AVCAIStateGroup_ScorpionKing@@ : CAIStateGroupBase (ghidra_out/rtti_bases.tsv). Members Ego_r.pdb at the retail offsets (sizeof 0x40,
// the vector 12 bytes): PArenaCentre (CIntelligentPointer<CThing>) +0x14, TrapThings +0x1C, bIsRangeAttack +0x28, ChargeCount +0x2C,
// PEnemy (CIntelligentPointer<CThingCreatureBase>) +0x30, EnemyKnockDownFrame +0x38, HealthAtLastTailStrike +0x3C (UpdateCombat reads
// +0x2C / +0x30 / +0x38 / +0x3C, 0x0097BDE7 .. 0x0097C3FF). Methods with the Ego_r.pdb spellings and access (donor order OnReplace
// 0x009A0450, Charge 0x009A0460, SpawnBabies 0x009A04D0, HasEnemyBeenKnockedDown 0x009A04E0, IsStillRunnable 0x009A0500, IsRunnable
// 0x009A05B0, FindHitEvent 0x009A0760, Cleanup 0x009A0800, Initialise 0x009A0900, UpdateCombat 0x009A0B40, UpdatePhase2 0x009A14A0,
// Update 0x009A1500; retail OnReplace 0x0097B6F0, Cleanup 0x0097B780, IsStillRunnable 0x0097B870, IsRunnable 0x0097B900, FindHitEvent
// 0x0097BAA0, Initialise 0x0097BB30, UpdateCombat 0x0097BDA0, UpdatePhase2 0x0097C580, Update 0x0097C5E0; Charge / SpawnBabies /
// HasEnemyBeenKnockedDown have no retail copy: the same .cpp defines them before their callers, which expand them).
// Needs FABLE_RETAIL_CAISTATEGROUPBASE(_MEMBERS), FABLE_RETAIL_CINTELLIGENTPOINTER and the STLport containers.
#include "rebuild_abi.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"
class CAIBrain; class CThing; class CThingAICreature; class CThingCreatureBase; class CCharString; class C3DVector;
class CAIStateGroup_ScorpionKing : public CAIStateGroupBase {
public:
    virtual void OnReplace();                                            // 0x0097B6F0
    virtual void Cleanup();                                              // 0x0097B780
    virtual void Initialise(CAIBrain& brain, CThingAICreature& creature, long priority, EScriptAIPriority scriptPriority,
                            const CCharString& name);                    // 0x0097BB30
    virtual void Update();                                               // 0x0097C5E0
protected:
    virtual bool IsRunnable();                                           // 0x0097B900
    EAIActionReturn Charge(const C3DVector& target, float distance);     // expanded by UpdateCombat (Ego_r 0x009A0460)
    void SpawnBabies();                                                  // (Ego_r 0x009A04D0)
    bool HasEnemyBeenKnockedDown();                                      // expanded by UpdateCombat (Ego_r 0x009A04E0)
    bool IsStillRunnable();                                              // 0x0097B870
    bool FindHitEvent();                                                 // 0x0097BAA0
    void UpdateCombat();                                                 // 0x0097BDA0
    void UpdatePhase2();                                                 // 0x0097C580
    CIntelligentPointer<CThing>                PArenaCentre;             // +0x14
    std::vector<CIntelligentPointer<CThing> >  TrapThings;               // +0x1c
    bool                                       bIsRangeAttack;           // +0x28
    long                                       ChargeCount;              // +0x2c
    CIntelligentPointer<CThingCreatureBase>    PEnemy;                   // +0x30
    long                                       EnemyKnockDownFrame;      // +0x38
    float                                      HealthAtLastTailStrike;   // +0x3c
#ifdef FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING_RTTI_DECLS
    // Opt-in (NF319, 2026-11-23): declarations only, no layout change. Each member below is the one the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names at its address, in the PDB spelling (access, const, types); each overrides a virtual
    // its base CAIStateGroupBase chain declares at the same slot (no new slot).
    // 0x009031B6 vtable 0x0128D5B0 slot 8: ?GetStateGroupType@CAIStateGroup_ScorpionKing@@UBE?AW4EAIStateGroupType@@XZ (FableWin.pdb)
public:
    virtual EAIStateGroupType GetStateGroupType() const;              // 0x009031B6
protected:
#endif
#ifdef FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING_ALLOC_DECLS
    // Opt-in (agent BEH, 2026-12-06, row 0x00903424 CAIStateGroup_ScorpionKing::Alloc, which tail-jumps to it): the out-of-line default
    // constructor 0x00903177 ??0CAIStateGroup_ScorpionKing@@QAE@XZ (Ego_r.pdb + FableWin.pdb; public) and the static factory
    // ?Alloc@CAIStateGroup_ScorpionKing@@SIPAVCAIStateGroupBase@@XZ (Ego_r.pdb + FableWin.pdb). Declarations only, no layout change.
public:
    // R1: compiler-generated in Ego_r + FableWin
#ifndef FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING_IMPLICIT_CTOR   // opt-in (account C, 2026-12-26; row 0x00903177), rule R1: both PDBs mark this constructor compiler-generated and the class has an Alloc factory; the macro drops the declaration
    CAIStateGroup_ScorpionKing();                                         // 0x00903177
#endif
    static class CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
};
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CAIStateGroup_ScorpionKing = 0x44.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CAIStateGroup_ScorpionKing = 0x40.
// Retail evidence: 0 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

#pragma pack(push, 1)
#ifdef FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
class CCharString; class CAIStateGroupBase;
#endif
struct CAIStateGroup_ScorpionKing {
#ifdef FABLE_RETAIL_CAISTATEGROUP_GETNAME_ALLOC
static CCharString FABLE_FASTCALL GetName(); static CAIStateGroupBase* FABLE_FASTCALL Alloc();
#endif
    void*         __vftable;                                 // +0x00 vptr, or first dword of a flattened base subobject
    unsigned char _pad_0x04[0x4];                            // +0x04
    unsigned char _pad_0x08[0x4];                            // +0x08
    unsigned char _pad_0x0c[0x4];                            // +0x0c
    unsigned char _pad_0x10[0x4];                            // +0x10
    unsigned char PArenaCentre[0x8];                         // +0x14 CIntelligentPointer<CThing>
    unsigned char TrapThings[0xc];                           // +0x1c vector<CIntelligentPointer<CThing>,std::allocator<CIntelligentPointer<CThing>_>_>
    bool          bIsRangeAttack;                            // +0x28
    unsigned char _pad_0x29[0x3];                            // +0x29
    long          ChargeCount;                               // +0x2c
    unsigned char PEnemy[0x8];                               // +0x30 CIntelligentPointer<CThingCreatureBase>
    long          EnemyKnockDownFrame;                       // +0x38
    float         HealthAtLastTailStrike;                    // +0x3c
};
#pragma pack(pop)

FABLE_STATIC_ASSERT_AT(72, sizeof(CAIStateGroup_ScorpionKing) == 0x40);
FABLE_STATIC_ASSERT_AT(73, offsetof(CAIStateGroup_ScorpionKing, __vftable) == 0x0);
FABLE_STATIC_ASSERT_AT(74, offsetof(CAIStateGroup_ScorpionKing, PArenaCentre) == 0x14);
FABLE_STATIC_ASSERT_AT(75, offsetof(CAIStateGroup_ScorpionKing, TrapThings) == 0x1c);
FABLE_STATIC_ASSERT_AT(76, offsetof(CAIStateGroup_ScorpionKing, bIsRangeAttack) == 0x28);
FABLE_STATIC_ASSERT_AT(77, offsetof(CAIStateGroup_ScorpionKing, ChargeCount) == 0x2c);
FABLE_STATIC_ASSERT_AT(78, offsetof(CAIStateGroup_ScorpionKing, PEnemy) == 0x30);
FABLE_STATIC_ASSERT_AT(79, offsetof(CAIStateGroup_ScorpionKing, EnemyKnockDownFrame) == 0x38);
FABLE_STATIC_ASSERT_AT(80, offsetof(CAIStateGroup_ScorpionKing, HealthAtLastTailStrike) == 0x3c);

#endif // FABLE_RETAIL_CAISTATEGROUP_SCORPIONKING
#endif // FABLE_ENGINE_CAISTATEGROUP_SCORPIONKING_H
