// CTCLightningNode::CTCLightningNode(CThing* owner) -- construct the lightning node component: CTCBase(owner), three intelligent pointers (PParent, PSourceOfFaction, PSourceOfHit), a null PDef, Timer 0 and an empty LightningBranches vector
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E6D17, length 90 bytes.
// Leaf: ??0CTCLightningNode@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCLightningNode@@QAE@AAVCThing@@@Z).
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10 (x3).
// Vtables: CTCLightningNode @ 0x0124337C, CIntelligentPointer<CThing> @ 0x01238C6C (kept in ebx for two members),
// CIntelligentPointer<CThing const> @ 0x01237F1C.
// Layout: PDB CTCLightningNode (0x3c; retail 0x38 with the 12-byte vector): PParent +0x0c, PSourceOfFaction +0x14,
// PSourceOfHit +0x1c (8-byte intelligent pointers: vptr + item), PDef +0x24, Timer +0x28, LightningBranches +0x2c.
// No engine header exists; local model. Shape: the derived vtable store sits between the first member's `lea` and its base
// constructor call; each CIntelligentPointer<T> constructor is inline (out-of-line base constructor, then its own vtable
// store); the five trailing zero stores are PDef's, Timer's and the vector's inline initialisers sharing `xor eax,eax`.
// Size-optimised TU (`#pragma optimize("s", on)`): the pass-through `push dword ptr [esp+10h]` and the vtable constant
// cached in ebx.
#pragma optimize("s", on)
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"                     // CTCBase(CThing&) 0x00686800 ??0CTCBase@@QAE@AAVCThing@@@Z
class CThing;
class CLightningDef;
struct CLightningBranchPointer;

#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CIntelligentPointer.h"
class CCharString; enum ETCInterfaceType;


struct CLightningDefPointer {                      // CDefPointer<CLightningDef const>
    const CLightningDef* m_pDef;
    CLightningDefPointer() : m_pDef(0) { }
};

struct CLightningBranchVector {                    // STLport vector<CCountedPointer<CLightningBranch>>
    CLightningBranchPointer* _M_start;
    CLightningBranchPointer* _M_finish;
    CLightningBranchPointer* _M_end_of_storage;
    CLightningBranchVector() : _M_start(0), _M_finish(0), _M_end_of_storage(0) { }
};

class CTCLightningNode : public CTCBase {
// Virtual functions as retail declares them (FableWin.pdb class record, one PDB).
public:
    virtual ETCInterfaceType GetInterfaceType() const;
    virtual CCharString GetClassTypeName() const;
    virtual void OnInitialActivate();
    virtual void FrameUpdate();
    virtual bool HasFrameUpdate() const;
    virtual void OnKill();
    virtual void OnRemove();
 public:
    CIntelligentPointer<CThing>       PParent;            // +0x0c
    CIntelligentPointer<const CThing> PSourceOfFaction;   // +0x14
    CIntelligentPointer<CThing>       PSourceOfHit;       // +0x1c
    CLightningDefPointer              PDef;               // +0x24
    long                              Timer;              // +0x28
    CLightningBranchVector            LightningBranches;  // +0x2c
    CTCLightningNode(CThing& owner);
};

CTCLightningNode::CTCLightningNode(CThing& owner)
    : CTCBase(owner), Timer(0)
{
}

#ifdef _MSC_VER
#pragma optimize("", on)   // mode at the end of the file = mode of the template copies: speed
#endif
