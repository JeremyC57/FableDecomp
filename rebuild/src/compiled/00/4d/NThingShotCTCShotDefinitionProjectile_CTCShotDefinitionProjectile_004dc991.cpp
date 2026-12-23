// NThingShot::CTCShotDefinitionProjectile::CTCShotDefinitionProjectile(CThing*) -- CTCShotDefinitionBase(parent), own vtable, then the default-constructed Line1 primitive handle (+0x9c)
// Leaf: ??0CTCShotDefinitionProjectile@NThingShot@@QAE@PAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004DC991, length 49 bytes.
// Callees: NThingShot::CTCShotDefinitionBase::CTCShotDefinitionBase(CThing*) @ 0x007BF460, CBaseClass::CBaseClass @
// 0x0099A2D0 (the handle's base). Vtables 0x01240CCC = NThingShot::CTCShotDefinitionProjectile, 0x0122F598 =
// CEnginePrimitiveHandle (rtti-vtables.tsv). Callers: the FireballSpell (0x004DCAE9) and five sibling constructors.
// Layout: engine/CTCShotDefinitionProjectile.h (PDB) puts Line1 at +0xa0; the retail base CTCShotDefinitionBase is 0x9c
// bytes (12-byte HitThingsList vector, see the landed DrainLife constructor 0x004DB15E), so Line1 sits at +0x9c and the
// class is modelled locally.
// Shape: size TU (`push dword ptr [esp+0Ch]`, `and dword ptr [edi+4],0`) = `#pragma optimize("s", on)`; the handle is a
// member object with a `__forceinline` default constructor (a plain inline one is called out of line under "s"; CBaseClass() out of line, its own vtable, a null counted pointer from
// the embedded CIVCountedPointer's inline constructor), addressed through edi.
#include "fable_compiler.h"
// The shared handle in place of a local model without a destructor body: that model left a copy of ~CEnginePrimitiveHandle 0x0041C4A0 here that released nothing.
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
class CThing;

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy

namespace NThingShot {

class CTCShotDefinitionBase { public:
    virtual void v00();
    unsigned char _body[0x9c - 4];           // CTCBase + the shot fields (retail 0x9c bytes)
    CTCShotDefinitionBase(CThing* parent);   // 0x007BF460
};

struct CTCShotDefinitionProjectile : CTCShotDefinitionBase {
    CEnginePrimitiveHandle Line1;            // +0x9c (PDB +0xa0)
    virtual void v00();
    CTCShotDefinitionProjectile(CThing* parent);
};

CTCShotDefinitionProjectile::CTCShotDefinitionProjectile(CThing* parent)
    : CTCShotDefinitionBase(parent)
{
}

}