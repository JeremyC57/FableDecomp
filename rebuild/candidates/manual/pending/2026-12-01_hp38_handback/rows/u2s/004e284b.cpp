// CFlammableDef::CFlammableDef() -- the CSubDefClassBase base, this vtable, then the embedded EffectCreationSet (CFireEffectCreationSet) at +0x38
// Leaf: ??0CFlammableDef@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E284B, oracle length 26 bytes.
// Retail bytes:  push esi ; mov esi,ecx ; call CSubDefClassBase::CSubDefClassBase ; lea ecx,[esi+0x38] ; mov dword ptr [esi],offset CFlammableDef::`vftable' ; call CFireEffectCreationSet::CFireEffectCreationSet ; mov eax,esi ; pop esi ; ret
// HP38 port (F569-4): engine/CFlammableDef.h (PASS29 layout, CTOR opt-in) and engine/CFireEffectCreationSet.h (CTOR opt-in) in place of the
//   CBase_0044c0c0 / CMember_004e0a05 stand-ins: Ego_r.pdb / FableWin.pdb ??0CSubDefClassBase@@QAE@XZ (0x0044C0C0) and
//   ??0CFireEffectCreationSet@@QAE@XZ (0x004E0A05).
// Size-optimised (F519-3 placement): the deleting destructor this TU emits with the vftable is retail's 44-byte size-optimised
//   ??_GCFlammableDef@@UAEPAXI@Z (0x004E2869, the landed row is `#pragma optimize("s", on)` too), so the gained pick-any copy matches it.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_FLAMMABLE_INIT_FIRE_POINTS_PASS29
#define FABLE_RETAIL_CFLAMMABLEDEF_RTTI_DECLS
#define FABLE_RETAIL_CFLAMMABLEDEF_CTOR
#define FABLE_RETAIL_CFIREEFFECTCREATIONSET_CTOR
#include "engine/CFlammableDef.h"
#pragma optimize("s", on)

CFlammableDef::CFlammableDef()
{
}
