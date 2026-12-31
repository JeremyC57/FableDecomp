#ifndef FABLE_ENGINE_NUISYSTEM_CKEYREDEFINER_H
#define FABLE_ENGINE_NUISYSTEM_CKEYREDEFINER_H
// NUISystem::CKeyRedefiner (new, chunk 726). Ego_r.pdb CKeyRedefiner (504 bytes): PActionText +452, PKeyText +456,
// Actions list<EGameAction> +460, SubType +472, Definition CActionInputControl +476. Retail sits on the 0x194-byte retail
// CClickable and STLport's 4-byte list: PActionText +0x194, PKeyText +0x198, Actions +0x19C (the destructor 0x00558660 runs
// `lea ecx,[esi+19Ch]` into the list's ~_List_base 0x00558AA0), SubType +0x1A0, Definition +0x1A4 (28 bytes, cleared by
// the constructor 0x00558540), sizeof 0x1C0. Vtables 0x0124ADBC / 0x0124AD98 / 0x0124AD90. The selected redefiner is the
// private static member PActiveRedefiner 0x013B8AC8 (Ego_d.pdb ?PActiveRedefiner@CKeyRedefiner@NUISystem@@0PAV12@A; in the type records of all three).
#include "engine/NUISystem_CClickable.h"
#include "stlport/fable_containers.h"
#ifdef FABLE_RETAIL_CKEYREDEFINER_CTOR
#include "engine/CActionInputControl.h"
#endif
enum EGameAction;                                           // global engine enums (as engine/fable_nscript_forward.h)
enum EGameActionSubType;
class CActionInputControl;
namespace NUISystem {
class CText;
class CKeyRedefiner;
class CKeyRedefiner : public CClickable {
    static CKeyRedefiner* PActiveRedefiner;                 // 0x013B8AC8
public:
    CKeyRedefiner(long);
    CKeyRedefiner(const CKeyRedefiner&);
    virtual ~CKeyRedefiner();
#ifdef FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
    enum EGameActionSubType { ACTION_SUBTYPE_NONE, ACTION_SUBTYPE_1, ACTION_SUBTYPE_2,
        ACTION_SUBTYPE_3, ACTION_SUBTYPE_4, ACTION_SUBTYPE_5, ACTION_SUBTYPE_6,
        ACTION_SUBTYPE_7, ACTION_SUBTYPE_8, ACTION_SUBTYPE_9, ACTION_SUBTYPE_UP,
        ACTION_SUBTYPE_DOWN, ACTION_SUBTYPE_LEFT, ACTION_SUBTYPE_RIGHT };
    virtual void SetAction(const CActionInputControl&, const CCharString&);
    EGameActionSubType GetSubType() const { return SubType; }
    EGameAction GetAction() const { return Actions.front(); }
    void AddAlias(EGameAction action) { Actions.push_back(action); }
#else
    void AddAlias(EGameAction);
#endif
#ifdef FABLE_RETAIL_CKEYREDEFINER_OVERRIDES
    // Opt-in (kit NE3_ROW_FAULTS_2, row 0x00558540): the slots in which vtables 0x0124ADBC and 0x0124AD98 differ from CClickable's 0x0124BD2C and
    // 0x0124BD08; Ego_r.pdb / FableWin.pdb spellings of the landed rows. Declarations only, no layout change; SetAction is the one new slot.
    virtual void Initialise();                                      //  43 0x00558770
    virtual void ChangeState(unsigned long);                        //  48 0x00557C10
    virtual void ProcessEvent(EEvent);                              //   1 0x00557EB0 (CObserver's table)
    virtual void SetAction(const CActionInputControl&, const CCharString&);   // 150 0x005586A0
protected:
    virtual void OnHovered();                                       // 143 0x00557860
    virtual void OnUnhovered();                                     // 144 0x00557880
    virtual void OnLeftClicked();                                   // 146 0x00557850
    virtual void OnLeftUnclicked();                                 // 147 0x00557AF0
#endif
#ifdef FABLE_RETAIL_CKEYREDEFINER_ISUNDEFINED_DECL
    // Opt-in (row 0x00557940): Ego_r.pdb / FableWin.pdb ?IsUndefined@CKeyRedefiner@NUISystem@@QBE_NXZ. Declaration only.
public:
    bool IsUndefined() const;                                       // 0x00557940
#endif
#ifdef FABLE_RETAIL_CKEYREDEFINER_FORWARDS
    // Opt-in (PLAN6 producer P3, kit P3_KR_1; F1-H1, override of an existing NUISystem::CClickable slot, declaration only, no new slot, no layout change):
    // Ego_r.pdb + FableWin.pdb ?OnLeftClicked@CKeyRedefiner@NUISystem@@MAEXXZ: vtable 0x0124ADBC slot 146 = 0x00557850, a jmp to the base body 0x0055AF60.
protected:
    virtual void OnLeftClicked();                                   // 146 0x00557850
#endif
#ifdef FABLE_RETAIL_CKEYREDEFINER_RESETBUTTONCOUNTS
    // Opt-in (row 0x00557840): all three PDBs, a public static function and two private static counters. No layout change.
private:
    static long ContextButtonCount;                         // 0x013B8ACC
    static long QuickAccessButtonCount;                     // 0x013B8AD0
public:
    static void FABLE_FASTCALL ResetButtonCounts();         // 0x00557840
#endif
protected:
    CText* PActionText;                                     // +0x194
    CText* PKeyText;                                        // +0x198
    std::list<EGameAction,std::allocator<EGameAction> > Actions;   // +0x19c
    EGameActionSubType SubType;                             // +0x1a0
#ifdef FABLE_RETAIL_CKEYREDEFINER_CTOR
    CActionInputControl Definition;                         // +0x1a4, typed for the constructor 0x00558540 (same 28 bytes)
#else
    unsigned char Definition[0x1c];                         // +0x1a4 CActionInputControl (GameAction, ControllerType,
                                                            // KeyboardKey, XboxButton, MouseButton, ControlDirection)
#endif
};
FABLE_STATIC_ASSERT_AT(32, sizeof(CKeyRedefiner)==0x1c0);
}
#endif
