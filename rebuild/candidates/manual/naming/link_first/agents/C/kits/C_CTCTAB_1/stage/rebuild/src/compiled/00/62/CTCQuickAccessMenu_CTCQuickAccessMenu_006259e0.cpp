// CTCQuickAccessMenu::CTCQuickAccessMenu(CThing& thing) -- CTCBase(thing), own vtable, inactive, no components, not quitting, then join the global update list
// Leaf: ??0CTCQuickAccessMenu@@QAE@AAVCThing@@@Z
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CTCQuickAccessMenu@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CTCQuickAccessMenu@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Naming (NF449 gen, 2026-11-25): callee-only respell of this row's base / member construct calls to the PDB constructor spelling
//   (T1 tracker; target self rows' Leaf): the row's own bodiless model ctor takes the PDB parameter types, call sites pass *x:
//   0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z (was ??0CTCBase@@QAE@PAVCThing@@@Z)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006259E0, length 48 bytes.
// Callees: CTCBase::CTCBase(CThing*) @ 0x00686800 (manifest "CEngineSubPrimitive2DClockSprite", propagated),
// CTCBase::AddToGlobalTCs() @ 0x00686ED0 (manifest "std::list::push_back", propagated; named by the landed
// CTCActionUseBuyHouse constructor 0x0072E690). Vtable 0x01258B74 = CTCQuickAccessMenu (rtti-vtables.tsv).
// Layout = Ego_r.pdb CTCQuickAccessMenu (0x38) with the 12-byte retail vector: Active +0x0c, Components
// (vector<NUISystem::CComponent*>) +0x10, Quitting +0x1c; LastRenderTime / FirstRenderFrame are left uninitialised.
// Shape: speed TU (`mov eax,[esp+4] ; push eax`); all initialisers follow the derived vtable store from one `xor eax,eax`
// (the two bools as `al`, the vector's three pointers through its inline zeroing constructor), then the body's call.
#define FABLE_RETAIL_CTCWIFE_MARRY
#define FABLE_RETAIL_CTCBASE_ADDTOGLOBALTCS
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CCharString; class CEnginePrimitivePrepareInfo; enum ETCInterfaceType;
class CThing;


namespace NUISystem { class CComponent; }
struct CRetailVector_Component {                            // retail std::vector, 12 bytes
    NUISystem::CComponent** _Myfirst;
    NUISystem::CComponent** _Mylast;
    NUISystem::CComponent** _Myend;
    CRetailVector_Component() : _Myfirst(0), _Mylast(0), _Myend(0) { }
};

class CTCQuickAccessMenu : public CTCBase {   // vtable 0x01258B74
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual ~CTCQuickAccessMenu();   // 0x00625A20, called by the deleting destructor 0x00628610
    virtual void OnCreate();
    virtual void DrawPreparePrimitivesForRendering(const CEnginePrimitivePrepareInfo &);
    virtual void GlobalUpdate(bool);
public:
    bool                    Active;                         // +0x0c
    CRetailVector_Component Components;                     // +0x10
    bool                    Quitting;                       // +0x1c
    double                  LastRenderTime;                 // +0x20
    bool                    FirstRenderFrame;               // +0x28
    CTCQuickAccessMenu(CThing& thing);
};

CTCQuickAccessMenu::CTCQuickAccessMenu(CThing& thing)
    : CTCBase(thing)
    , Active(false)
    , Components()
    , Quitting(false)
{
    AddToGlobalTCs();
}