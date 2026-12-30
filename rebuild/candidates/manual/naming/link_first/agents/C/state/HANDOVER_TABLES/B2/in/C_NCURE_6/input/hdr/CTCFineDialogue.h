#ifndef FABLE_ENGINE_CTCFINEDIALOGUE_H
#define FABLE_ENGINE_CTCFINEDIALOGUE_H
// CTCFineDialogue: base and virtual functions of FableWin.pdb's class record, members of Ego_r.pdb.
#include "rebuild_abi.h"
#ifndef FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE
#endif
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing; class CTCVillage;
class CTCFineDialogue : public CTCBase {
// Every virtual function of the class, in the order of the FableWin.pdb class record.
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCFineDialogue();
    virtual bool HasFrameUpdate() const;
    virtual void GlobalUpdate(bool);
public:                                                     // class table 0x01270274, 0x1c bytes
    long        Fine;                                       // +0x0c
    long        Money;                                      // +0x10
    bool        GivePlayerChanceToPayFine;                  // +0x14
    bool        WaitingForConfirmation;                     // +0x15
    CTCVillage* Village;                                    // +0x18
    CTCFineDialogue(CThing& thing);                         // 0x007E2730, ??0CTCFineDialogue@@QAE@AAVCThing@@@Z
#ifdef FABLE_RETAIL_CTCFINEDIALOGUE_RESET
    // Opt-in (rows 0x007E2780, 0x0065B0B4): ?Reset@CTCFineDialogue@@QAEXXZ. Declaration only: no layout change.
    void Reset();                                           // 0x007E2780
#endif
};
#endif
