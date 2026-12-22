// CTCStockItem::~CTCStockItem() -- destroy the PrimHandle CEnginePrimitiveHandle member (tell the primitive it loses its last handle, drop the counted pointer, CBaseClass base), then tail-call the CTCBase destructor
// Leaf: ??1CTCStockItem@@UAE@XZ
// Retail: Fable.exe 0x004DE44D, 101 bytes (size TU: odd start, `and dword ptr [m],0`; base destructor as `jmp`).
// Identity: the manifest label "CTCShotDefinitionProjectile::~CTCShotDefinitionProjectile" is a byte-twin propagation;
// this body is called only by 0x004DE431 = slot 0 (deleting dtor) of vtable 0x01240C1C = CTCStockItem, whose ctor
// 0x004DC737 builds the handle at +0x14. No own vtable store: modelled `__declspec(novtable)`.
// Callees: the primitive's virtual slot 3 (+0x0C) and slot 1 (+0x04), CBaseClass::~CBaseClass @ 0x0099A2E0,
// CTCBase::~CTCBase @ 0x00686830.
// Layout = Ego_r.pdb CTCStockItem (0x1C): ForSale +0x0C, Stealable +0x0D, Initialised +0x0E, Price +0x10, PrimHandle
// (CEnginePrimitiveHandle, vtable 0x0122F598, counted Data +4) +0x14. Handle model = landed 0x00BDFD80 (graphics layer) with the size TU's
// __forceinline GetRefCount() ternary (`Object ? RefCount : 0` == 1).
#include "fable_compiler.h"
// The shared handle in place of a local model with an extra virtual: that model left a two-slot copy of the vftable 0x0122F598 (retail has one slot) here.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s", on)
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
class CThing;
class CTCBase { public:
    virtual ~CTCBase();                            // 0x00686830
    CThing* ParentThing;                           // +0x04
    bool    ToBeRemoved;                           // +0x08
    bool    IsInGlobalUpdateTCs;                   // +0x09
};
struct __declspec(novtable) CTCStockItem : CTCBase {   // vtable 0x01240C1C
    bool                   ForSale;                // +0x0c
    bool                   Stealable;              // +0x0d
    bool                   Initialised;            // +0x0e
    long                   Price;                  // +0x10
    CEnginePrimitiveHandle PrimHandle;             // +0x14
    ~CTCStockItem();
};

CTCStockItem::~CTCStockItem()
{
}