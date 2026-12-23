#ifndef FABLE_ENGINE_NUISYSTEM_CKEYREDEFINER_H
#define FABLE_ENGINE_NUISYSTEM_CKEYREDEFINER_H
// NUISystem::CKeyRedefiner (new, chunk 726). Ego_r.pdb CKeyRedefiner (504 bytes): PActionText +452, PKeyText +456,
// Actions list<EGameAction> +460, SubType +472, Definition CActionInputControl +476. Retail sits on the 0x194-byte retail
// CClickable and STLport's 4-byte list: PActionText +0x194, PKeyText +0x198, Actions +0x19C (the destructor 0x00558660 runs
// `lea ecx,[esi+19Ch]` into the list's ~_List_base 0x00558AA0), SubType +0x1A0, Definition +0x1A4 (28 bytes, cleared by
// the constructor 0x00558540), sizeof 0x1C0. Vtables 0x0124ADBC / 0x0124AD98 / 0x0124AD90. The selected redefiner is the
// global 0x013B8AC8 (established spelling NUISystem::g_pSelectedKeyRedefiner; the data symbol is in neither PDB name list).
#include "engine/NUISystem_CClickable.h"
#include "stlport/fable_containers.h"
#ifdef FABLE_RETAIL_CKEYREDEFINER_CTOR
#include "engine/CActionInputControl.h"
#endif
enum EGameAction;                                           // global engine enums (as engine/fable_nscript_forward.h)
enum EGameActionSubType;
class CActionInputControl;
class CActionInputControl; class CCharString;
namespace NUISystem { enum EEvent; }
namespace NUISystem {
class CText;
class CKeyRedefiner;
extern CKeyRedefiner* g_pSelectedKeyRedefiner;              // 0x013B8AC8
class CKeyRedefiner : public CClickable {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ~CKeyRedefiner();
    virtual void Initialise();
    virtual void ChangeState(unsigned long);
    virtual void ProcessEvent(NUISystem::EEvent);
    virtual void SetAction(const CActionInputControl &, const CCharString &);
protected:
    virtual void OnHovered();
    virtual void OnUnhovered();
    virtual void OnLeftClicked();
    virtual void OnLeftUnclicked();

public:
    CKeyRedefiner(long);
    CKeyRedefiner(const CKeyRedefiner&);
#ifdef FABLE_RETAIL_REDEFINER_LIST_GENERATE_PASS29
    enum EGameActionSubType { ACTION_SUBTYPE_NONE, ACTION_SUBTYPE_1, ACTION_SUBTYPE_2,
        ACTION_SUBTYPE_3, ACTION_SUBTYPE_4, ACTION_SUBTYPE_5, ACTION_SUBTYPE_6,
        ACTION_SUBTYPE_7, ACTION_SUBTYPE_8, ACTION_SUBTYPE_9, ACTION_SUBTYPE_UP,
        ACTION_SUBTYPE_DOWN, ACTION_SUBTYPE_LEFT, ACTION_SUBTYPE_RIGHT };
    EGameActionSubType GetSubType() const { return SubType; }
    EGameAction GetAction() const { return Actions.front(); }
    void AddAlias(EGameAction action) { Actions.push_back(action); }
#else
    void AddAlias(EGameAction);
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
