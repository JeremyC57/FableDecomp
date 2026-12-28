// CTCBuyableHouse::~CTCBuyableHouse() -- destroy the wife and sign-post thing pointers and the def pointer, then CTCBase
// Leaf: ??1CTCBuyableHouse@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C1BE0, length 59 bytes (+5 int3; speed-optimised: the def pointer's zero
// store is `mov dword ptr [esi+0Ch],0`). Called by the scalar deleting destructor 0x006C1BC0 (CTCBuyableHouse vtable
// 0x0125D6A4 slot 0); the manifest label "~CTCDExplosion" is propagated.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10 (x3), CTCBase::~CTCBase @ 0x00686830 (tail jump).
// Shape: reverse member order (PDB names and offsets, identical in retail): WifeLivingHere +0x38, DressingSignPost +0x2c,
// MainSignPost +0x24, then the inlined CDefPointer release of PDef (+0x0c).
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CTCBase.h"
#include "engine/CDefPointer.h"
#include "engine/CIntelligentPointer.h"
class CBuyableHouseDef;

// novtable: retail's destructor stores no table of its own.
class __declspec(novtable) CTCBuyableHouse : public CTCBase { public:
    CDefPointer<const CBuyableHouseDef> PDef;   // +0x0c
    bool IsScripted;                        // +0x10
    bool OwnedByPlayer;                     // +0x11
    bool Rented;                            // +0x12
    long DaySomeoneWillMoveIn;              // +0x14
    long DayNextRentIsDue;                  // +0x18
    long CurrentDressLevel;                 // +0x1c
    long MaxDressLevel;                     // +0x20
    CIntelligentPointer<CThing> MainSignPost;   // +0x24
    CIntelligentPointer<CThing> DressingSignPost;   // +0x2c
    long FrameToNextCheckIfWeNeedToCreateAnything;  // +0x34
    CIntelligentPointer<CThing> WifeLivingHere; // +0x38
    bool InitiallySetupDressLevel;          // +0x40
    long VirtualMoneyBags;                  // +0x44
    bool HasPreviouslyBeenBuyable;          // +0x48
    bool IsResidential;                     // +0x49
    virtual ~CTCBuyableHouse();
};

CTCBuyableHouse::~CTCBuyableHouse()
{
}
