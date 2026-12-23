// CTCBuyableHouse::CTCBuyableHouse(CThing& owner) -- CTCBase(owner), own vtable, empty def pointer, every flag and counter cleared (rent due day = LONG_MAX), the three sign/wife intelligent pointers default-built, IsResidential = true
// Leaf: ??0CTCBuyableHouse@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model (CTCBase, which bound a made-up constructor name to
//   0x00686800) is gone; the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it.
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006BF8A0, length 120 bytes (+8 int3 padding). `ret 4`. Vtable 0x0125D6A4.
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (x3, each
// followed by the CIntelligentPointer vtable store 0x01238C6C: the default ctor, no SetPItem).
// Shape: one init list in declaration order with a shared zero register (ebx); DaySomeoneWillMoveIn is left alone.
// Layout: engine/CTCBuyableHouse.h (Ego_r.pdb, retail-identical): PDef +0xC, IsScripted +0x10, OwnedByPlayer +0x11, Rented +0x12,
// DaySomeoneWillMoveIn +0x14, DayNextRentIsDue +0x18, CurrentDressLevel +0x1C, MaxDressLevel +0x20, MainSignPost +0x24,
// DressingSignPost +0x2C, FrameToNextCheckIfWeNeedToCreateAnything +0x34, WifeLivingHere +0x38, InitiallySetupDressLevel +0x40,
// VirtualMoneyBags +0x44, HasPreviouslyBeenBuyable +0x48, IsResidential +0x49. The header flattens the vptrs and the pointer
// members, so the class is restated polymorphically with the same names and offsets.
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
class CBuyableHouseDef;
class CBaseObject;
class CBaseObjectPointer;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCharString; class CPersistContext; enum ETCInterfaceType;
template <class T> class CDefPointer { public:
    T* Object;
    CDefPointer() : Object(0) {}
};
class CTCBuyableHouse : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnCreate();
    virtual void OnInitialActivate();
    virtual void OnSerialise(CPersistContext &, bool);
    virtual bool IsComponentSerialisable() const;
    virtual bool HasFrameUpdate() const;
    virtual void FrameUpdate();
        // vtable 0x0125D6A4
public:
    CDefPointer<const CBuyableHouseDef> PDef;   // +0x0c
    bool IsScripted;                            // +0x10
    bool OwnedByPlayer;                         // +0x11
    bool Rented;                                // +0x12
    long DaySomeoneWillMoveIn;                  // +0x14
    long DayNextRentIsDue;                      // +0x18
    long CurrentDressLevel;                     // +0x1c
    long MaxDressLevel;                         // +0x20
    CIntelligentPointer<CThing> MainSignPost;           // +0x24
    CIntelligentPointer<CThing> DressingSignPost;       // +0x2c
    long FrameToNextCheckIfWeNeedToCreateAnything;  // +0x34
    CIntelligentPointer<CThing> WifeLivingHere;         // +0x38
    bool InitiallySetupDressLevel;              // +0x40
    long VirtualMoneyBags;                      // +0x44
    bool HasPreviouslyBeenBuyable;              // +0x48
    bool IsResidential;                         // +0x49
    CTCBuyableHouse(CThing& owner);
    virtual ~CTCBuyableHouse();
};

CTCBuyableHouse::CTCBuyableHouse(CThing& owner)
    : CTCBase(owner)
    , IsScripted(false)
    , OwnedByPlayer(false)
    , Rented(false)
    , DayNextRentIsDue(0x7fffffff)
    , CurrentDressLevel(0)
    , MaxDressLevel(0)
    , FrameToNextCheckIfWeNeedToCreateAnything(0)
    , InitiallySetupDressLevel(false)
    , VirtualMoneyBags(0)
    , HasPreviouslyBeenBuyable(false)
    , IsResidential(true)
{
}