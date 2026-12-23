// CTCActionUseBuyHouse::CTCActionUseBuyHouse(CThing&) -- CTCActionUseBase(owner) inline, own vtable, null def, no pending confirmation, join the global update list
// Leaf: ??0CTCActionUseBuyHouse
// Naming (NF457, r454b unit with 0x004D321B and 0x0072F040): the constructor takes `CThing&`, ??0CTCActionUseBuyHouse@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCActionUseBuyHouse@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged. The in-class CTCActionUseBase model above keeps its (CThing*) form (its COMDAT would otherwise collide with the 0x004DA939 row).
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0072E690, length 47 bytes (+ int3 padding).
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800 (manifest "CEngineSubPrimitive2DClockSprite" is a
// propagated name), CTCBase::AddToGlobalTCs() @ 0x00686ED0 (tests IsInGlobalUpdateTCs at +9 and
// links `this` into the global update list -- the counterpart of the landed RemoveFromGlobalTCs
// 0x00686DF0; the manifest's "std::list::push_back" label is a propagated name).
// Own vtable 0x01266A7C = CTCActionUseBuyHouse (rtti-vtables.tsv).
//
// Layout = Ego_r.pdb CTCActionUseBuyHouse (0x20 bytes): CTCActionUseBase 0x14 {CTCBase 0xc,
// PActionUseDef +0x0c, Usable +0x10}, CDefPointer<CBuyHouseDef> PDef +0x14, WaitingForConfirmation +0x18,
// HouseQuestion +0x1c (left uninitialised).
// Shape: this speed-optimised module inlines the CTCActionUseBase constructor (its own out-of-line copy
// is the /Os 0x004DA939): the base's two members are stored BEFORE the derived vtable (the base's
// vtable store is dead and dropped), the derived members after it from one zero register, then the
// body's call. engine/CTCBase.h holds the layout only, so the root is modelled as `CTCBase`.
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CThing; enum ETCInterfaceType; enum EWhenToActivate;
class CThing;
class CActionUseDef;
class CBuyHouseDef;


template<class T>
class CDefPointer { public:
    const T* m_pDef;
    CDefPointer() : m_pDef(0) { }
};

class CTCActionUseBase : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void OnActionUse(CThing &);
    virtual EWhenToActivate GetWhenToActivate() const;
    virtual bool IsUsableWhileThingPerformingAction() const;
    virtual bool IsToActuallyUseActionUseAsIntendedGoddammitWeReallyHaveGotOurselvesInAMess() const;
 public:                   // vtable 0x0123F09C
    CDefPointer<CActionUseDef> PActionUseDef;               // +0x0c
    bool                       Usable;                      // +0x10
    CTCActionUseBase(CThing* owner) : CTCBase(*owner), Usable(true) { }
};

struct CTCActionUseBuyHouse : CTCActionUseBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCActionUseBuyHouse();
    virtual void OnCreate();
    virtual void OnActionUse(CThing &);
    virtual void GlobalUpdate(bool);
            // vtable 0x01266A7C
    CDefPointer<CBuyHouseDef> PDef;                         // +0x14
    bool                      WaitingForConfirmation;       // +0x18
    long                      HouseQuestion;                // +0x1c
    CTCActionUseBuyHouse(CThing& owner);
};

CTCActionUseBuyHouse::CTCActionUseBuyHouse(CThing& owner)
    : CTCActionUseBase(&owner)
    , WaitingForConfirmation(false)
{
    AddToGlobalTCs();
}