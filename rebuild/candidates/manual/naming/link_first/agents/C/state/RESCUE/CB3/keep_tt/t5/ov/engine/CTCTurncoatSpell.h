#ifndef FABLE_ENGINE_CTCTURNCOATSPELL_H
#define FABLE_ENGINE_CTCTURNCOATSPELL_H
#ifdef FABLE_RETAIL_CTCTURNCOATSPELL
// Retail opt-in (w22 agent2027, row 0x007C6E50 CTCTurncoatSpell::FrameUpdate): the polymorphic retail class on CTCBase (RTTI
// .?AVCTCTurncoatSpell@@ : CTCBase, vtable 0x0126E5C4: slot 2 OnRemove 0x007C75E0, 8 HasFrameUpdate 0x007C77C0, 9 FrameUpdate
// 0x007C6E50, 14 OnKill 0x007C75A0, 21 GetInterfaceType 0x007C7790, 22 GetClassTypeName 0x007C77A0). Members in the Ego_r.pdb order
// and spelling (struct_layouts_egor.tsv, 0x9C there) with the retail 0x34-byte CWillButtonHelperTimer (12-byte STLport vector), so
// every member after the timer sits 4 bytes lower than the PDB says: PDef +0x40, PTarget +0x44 (CIntelligentPointer is pack(1)),
// LevelOfSpell +0x4C, LoopingSound +0x50, AccModifyStamina +0x60, StaminaModify +0x64, AccModifyResistance +0x6C, ResistanceModify +0x70,
// TurncoatingEffectOnMeOutOfRange +0x84, InRange +0x8C, CurXPFrameCounter +0x90, XPFrameCounter +0x94 (FrameUpdate reads every one of
// these offsets; the landed StopTurncoatingEffects 0x007C6DA0 / StartTurncoatingEffects 0x007C6AA0 / SetPTarget 0x007C6940 agree);
// sizeof 0x98 (Alloc). Method set: Ego_r.pdb + FableWin.pdb ?..@CTCTurncoatSpell@@ spellings (access from the mangled names: public
// FrameUpdate / OnKill / OnRemove / SetPTarget / CancelMove / SetAICast, private StartTurncoatingEffects / StopTurncoatingEffects /
// FinalCleanup). Member access is not recorded in the name sets: kept private. Declarations only.
#include "engine/CTCBase.h"
#include "engine/CWillButtonHelperTimer.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/ETCInterfaceType.h"
class CThing;
class CThingCreatureBase;
class CSpecialAbilitiesTurncoatSpellDef;
#ifdef FABLE_RETAIL_VT_CTCTURNCOATSPELL
class CCharString; enum ETCInterfaceType;
#endif
class CTCTurncoatSpell : public CTCBase {
#ifdef FABLE_RETAIL_VT_CTCTURNCOATSPELL
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCTurncoatSpell();
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
#endif
public:
    static ETCInterfaceType __fastcall StatGetInterfaceType() { return TCI_TURNCOAT_SPELL; }
    static CTCBase* __fastcall Alloc(CThing&);
    CTCTurncoatSpell(CThing&);                                           // 0x007C6760
#ifndef FABLE_RETAIL_VT_CTCTURNCOATSPELL
    virtual ~CTCTurncoatSpell();
#endif
#ifndef FABLE_RETAIL_VT_CTCTURNCOATSPELL
    virtual ETCInterfaceType GetInterfaceType() const;                   // 0x007C7790
#endif
#ifndef FABLE_RETAIL_VT_CTCTURNCOATSPELL
    virtual CCharString GetClassTypeName() const;                        // 0x007C77A0
#endif
#ifndef FABLE_RETAIL_VT_CTCTURNCOATSPELL
    virtual bool HasFrameUpdate() const;                                 // 0x007C77C0
#endif
#ifndef FABLE_RETAIL_VT_CTCTURNCOATSPELL
    virtual void FrameUpdate();                                          // 0x007C6E50
#endif
#ifndef FABLE_RETAIL_VT_CTCTURNCOATSPELL
    virtual void OnKill();                                               // 0x007C75A0
#endif
#ifndef FABLE_RETAIL_VT_CTCTURNCOATSPELL
    virtual void OnRemove();                                             // 0x007C75E0
#endif
    void SetAICast(long);                                                // 0x007C66E0
    void SetPTarget(CThingCreatureBase*);                                // 0x007C6940
    void CancelMove();                                                   // 0x007C6A40
private:
    void StartTurncoatingEffects();                                      // 0x007C6AA0
    void StopTurncoatingEffects();                                       // 0x007C6DA0
    void FinalCleanup();                                                 // 0x007C7560
    CWillButtonHelperTimer Timer;                                        // +0x0c
    CDefPointer<const CSpecialAbilitiesTurncoatSpellDef> PDef;           // +0x40
    CIntelligentPointer<CThingCreatureBase> PTarget;                     // +0x44
    long LevelOfSpell;                                                   // +0x4c
    unsigned long LoopingSound;                                          // +0x50
    CIntelligentPointer<CThing> PItemRemoved;                            // +0x54
    float PerFrameStaminaModify;                                         // +0x5c
    float AccModifyStamina;                                              // +0x60
    long StaminaModify;                                                  // +0x64
    float PerFrameResistanceModify;                                      // +0x68
    float AccModifyResistance;                                           // +0x6c
    long ResistanceModify;                                               // +0x70
    CIntelligentPointer<CThing> TurncoatingEffectOnMe;                   // +0x74
    CIntelligentPointer<CThing> TurncoatingEffectOnTarget;               // +0x7c
    CIntelligentPointer<CThing> TurncoatingEffectOnMeOutOfRange;         // +0x84
    bool InRange;                                                        // +0x8c
    long CurXPFrameCounter;                                              // +0x90
    long XPFrameCounter;                                                 // +0x94
};
FABLE_STATIC_ASSERT(sizeof(CTCTurncoatSpell) == 0x98);
#else
// GENERATED by tools/decomp_pipeline/gen_class_headers.py -- do not edit by hand.
// Donor: Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) sizeof CTCTurncoatSpell = 0x9c.
// Container layout: retail STLport 4.6 (list 4, vector/map/set/string/CArray 0xc, deque 0x28, CVectorMap 0x10, bases from Fable.exe RTTI): sizeof CTCTurncoatSpell = 0x98.
// Retail evidence: 1 trusted landed function(s); reconciliation clean.
// Members are original Lionhead names; `_pad_*` are unnamed bytes; opaque
// `unsigned char X[N]` members carry their real (composite/template) type in a comment.
#include <stddef.h>
#include "rebuild_abi.h"

class CDefPointeeBase;

#pragma pack(push, 1)
#ifdef FABLE_RETAIL_VT_CTCTURNCOATSPELL
class CCharString; enum ETCInterfaceType;
#endif
class CTCTurncoatSpell {
#ifdef FABLE_RETAIL_VT_CTCTURNCOATSPELL
// Off by default. Every virtual function of the class, in the order of the FableWin.pdb class record. Declarations only.
public:
    CTCTurncoatSpell(CThing &);
public:
    virtual ~CTCTurncoatSpell();
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
    virtual void OnKill();
    virtual void OnRemove();
#endif
public:
#ifndef FABLE_RETAIL_CTCTURNCOATSPELL_VSLOTS
    void*            __vftable;                              // +0x00 vptr, or first dword of a flattened base subobject
#endif
    unsigned char    _pad_0x04[0x4];                         // +0x04
    unsigned char    _pad_0x08[0x4];                         // +0x08
    unsigned char    Timer[0x34];                            // +0x0c CWillButtonHelperTimer
    CDefPointeeBase* PDef_Object;                            // +0x40 CDefPointer<CSpecialAbilitiesTurncoatSpellDef_const_>::Object
    unsigned char    PTarget[0x8];                           // +0x44 CIntelligentPointer<CThingCreatureBase>
    long             LevelOfSpell;                           // +0x4c
    unsigned long    LoopingSound;                           // +0x50
    unsigned char    PItemRemoved[0x8];                      // +0x54 CIntelligentPointer<CThing>
    float            PerFrameStaminaModify;                  // +0x5c
    float            AccModifyStamina;                       // +0x60
    long             StaminaModify;                          // +0x64
    float            PerFrameResistanceModify;               // +0x68
    float            AccModifyResistance;                    // +0x6c
    long             ResistanceModify;                       // +0x70
    unsigned char    TurncoatingEffectOnMe[0x8];             // +0x74 CIntelligentPointer<CThing>
    unsigned char    TurncoatingEffectOnTarget[0x8];         // +0x7c CIntelligentPointer<CThing>
    unsigned char    TurncoatingEffectOnMeOutOfRange[0x8];   // +0x84 CIntelligentPointer<CThing>
    bool             InRange;                                // +0x8c
    unsigned char    _pad_0x8d[0x3];                         // +0x8d
    long             CurXPFrameCounter;                      // +0x90
    long             XPFrameCounter;                         // +0x94
#ifdef FABLE_RETAIL_CTCTURNCOATSPELL_VSLOTS
    // agentFAM03 (2026-11-11): retail virtuals missing from this declaration, declaration only (no layout change).
    // Slots: the TLC vtable aligned with the Xbox 360 Test PDB order on TLC-named slots; spellings: Ego_r / FableWin name sets.
public:
#ifndef FABLE_RETAIL_VT_CTCTURNCOATSPELL
    virtual bool HasFrameUpdate() const;  // slot 8, 0x007C77C0
#endif
public:
#endif
};
#pragma pack(pop)

FABLE_STATIC_ASSERT(sizeof(CTCTurncoatSpell) == 0x98);
#ifndef FABLE_RETAIL_CTCTURNCOATSPELL_VSLOTS
FABLE_STATIC_ASSERT_AT(113, offsetof(CTCTurncoatSpell, __vftable) == 0x0);
#endif
FABLE_STATIC_ASSERT_AT(115, offsetof(CTCTurncoatSpell, Timer) == 0xc);
FABLE_STATIC_ASSERT_AT(116, offsetof(CTCTurncoatSpell, PDef_Object) == 0x40);
FABLE_STATIC_ASSERT_AT(117, offsetof(CTCTurncoatSpell, PTarget) == 0x44);
FABLE_STATIC_ASSERT_AT(118, offsetof(CTCTurncoatSpell, LevelOfSpell) == 0x4c);
FABLE_STATIC_ASSERT_AT(119, offsetof(CTCTurncoatSpell, LoopingSound) == 0x50);
FABLE_STATIC_ASSERT_AT(120, offsetof(CTCTurncoatSpell, PItemRemoved) == 0x54);
FABLE_STATIC_ASSERT_AT(121, offsetof(CTCTurncoatSpell, PerFrameStaminaModify) == 0x5c);
FABLE_STATIC_ASSERT_AT(122, offsetof(CTCTurncoatSpell, AccModifyStamina) == 0x60);
FABLE_STATIC_ASSERT_AT(123, offsetof(CTCTurncoatSpell, StaminaModify) == 0x64);
FABLE_STATIC_ASSERT_AT(124, offsetof(CTCTurncoatSpell, PerFrameResistanceModify) == 0x68);
FABLE_STATIC_ASSERT_AT(125, offsetof(CTCTurncoatSpell, AccModifyResistance) == 0x6c);
FABLE_STATIC_ASSERT_AT(126, offsetof(CTCTurncoatSpell, ResistanceModify) == 0x70);
FABLE_STATIC_ASSERT_AT(127, offsetof(CTCTurncoatSpell, TurncoatingEffectOnMe) == 0x74);
FABLE_STATIC_ASSERT_AT(128, offsetof(CTCTurncoatSpell, TurncoatingEffectOnTarget) == 0x7c);
FABLE_STATIC_ASSERT_AT(129, offsetof(CTCTurncoatSpell, TurncoatingEffectOnMeOutOfRange) == 0x84);
FABLE_STATIC_ASSERT_AT(130, offsetof(CTCTurncoatSpell, InRange) == 0x8c);
FABLE_STATIC_ASSERT_AT(131, offsetof(CTCTurncoatSpell, CurXPFrameCounter) == 0x90);
FABLE_STATIC_ASSERT_AT(132, offsetof(CTCTurncoatSpell, XPFrameCounter) == 0x94);

#endif // FABLE_RETAIL_CTCTURNCOATSPELL
#endif // FABLE_ENGINE_CTCTURNCOATSPELL_H
