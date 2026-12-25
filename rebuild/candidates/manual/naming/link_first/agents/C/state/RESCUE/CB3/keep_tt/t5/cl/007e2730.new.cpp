// CTCFineDialogue::CTCFineDialogue(CThing* thing) -- CTCBase(thing), own vtable, give the player the chance to pay, not waiting for confirmation, then join the global update list
// Leaf: ??0CTCFineDialogue@@QAE@AAVCThing@@@Z
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007E2730, length 40 bytes.
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800 (manifest "CEngineSubPrimitive2DClockSprite", propagated),
// CTCBase::AddToGlobalTCs() @ 0x00686ED0 (named by the landed CTCActionUseBuyHouse constructor 0x0072E690).
// Vtable 0x01270274 = CTCFineDialogue (rtti-vtables.tsv): the chunk label "CTCQuickAccessMenu::CTCQuickAccessMenu" is propagated.
// Layout = Ego_r.pdb CTCFineDialogue (0x1c): Fine +0x0c, Money +0x10, GivePlayerChanceToPayFine +0x14,
// WaitingForConfirmation +0x15, Village +0x18 (Fine, Money and Village are left uninitialised).
// Shape: speed TU; `mov ecx,esi` for the body call is hoisted above the vtable store, the two bool initialisers are byte
// immediates after it.
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; enum ETCInterfaceType;
class CThing;


class CTCVillage;

class CTCFineDialogue : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCFineDialogue();
    virtual bool HasFrameUpdate() const;
    virtual void GlobalUpdate(bool);
 public:                    // vtable 0x01270274
    long        Fine;                                       // +0x0c
    long        Money;                                      // +0x10
    bool        GivePlayerChanceToPayFine;                  // +0x14
    bool        WaitingForConfirmation;                     // +0x15
    CTCVillage* Village;                                    // +0x18
    CTCFineDialogue(CThing& thing);
};

CTCFineDialogue::CTCFineDialogue(CThing& thing)
    : CTCBase(thing)
    , GivePlayerChanceToPayFine(true)
    , WaitingForConfirmation(false)
{
    AddToGlobalTCs();
}