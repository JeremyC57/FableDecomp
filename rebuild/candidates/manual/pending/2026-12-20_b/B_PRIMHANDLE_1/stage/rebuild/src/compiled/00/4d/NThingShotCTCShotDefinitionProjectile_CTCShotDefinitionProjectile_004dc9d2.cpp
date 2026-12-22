// NThingShot::CTCShotDefinitionProjectile::~CTCShotDefinitionProjectile() -- destroy the Line1 CEnginePrimitiveHandle member (tell the primitive it loses its last handle, drop the counted pointer, CBaseClass base), then tail-call the CTCShotDefinitionBase destructor
// Leaf: ??1CTCShotDefinitionProjectile@NThingShot@@UAE@XZ
// Retail: Fable.exe 0x004DC9D2, 104 bytes (size TU: odd start, `and dword ptr [m],0`; base destructor as `jmp`).
// Class: NThingShot::CTCShotDefinitionProjectile, vtable 0x01240CCC (rtti-vtables slot 0 = deleting dtor 0x004DEA77, which
// calls this body). The body stores no vtable of its own (only the handle's 0x0122F598), so the class is modelled
// `__declspec(novtable)` with an empty destructor.
// Callees: the primitive's virtual slot 3 (+0x0C, OnLastHandleReleased(handle)) and slot 1 (+0x04, Destroy on the last
// reference), CBaseClass::~CBaseClass @ 0x0099A2E0, CTCShotDefinitionBase::~CTCShotDefinitionBase @ 0x007BF2B0.
// Layout: retail Line1 (CEnginePrimitiveHandle: vptr +0, counted Data +4) at +0x9C (PDB 0xA0; the base sits 4 bytes
// below the PDB after HitThingsList). Handle model = the landed CLocalDetailPrimitiveMesh dtor 0x00BDFD80 with the size TU's
// __forceinline GetRefCount() ternary (`Object ? RefCount : 0` == 1) (graphics
// layer: CEnginePrimitiveHandle vtable 0x0122F598, CBaseClass vtable 0x01231710).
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
namespace NThingShot {
class CTCShotDefinitionBase { public:
    virtual ~CTCShotDefinitionBase();              // 0x007BF2B0
    unsigned char _pad04[0x9c - 0x04];
};
struct __declspec(novtable) CTCShotDefinitionProjectile : CTCShotDefinitionBase {   // vtable 0x01240CCC
    CEnginePrimitiveHandle Line1;                  // +0x9c
    ~CTCShotDefinitionProjectile();
};

CTCShotDefinitionProjectile::~CTCShotDefinitionProjectile()
{
}
}