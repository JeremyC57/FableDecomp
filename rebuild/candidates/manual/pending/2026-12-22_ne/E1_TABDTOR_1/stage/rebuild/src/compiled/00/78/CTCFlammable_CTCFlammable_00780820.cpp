// CTCFlammable::CTCFlammable(CThing&) -- CTCBase(thing), the flammable vtable, a null def pointer, an empty fire-point vector, not burning, fire damage frame / resistance / strength / damage caused zeroed and both per-point flags cleared
// Leaf: ??0CTCFlammable@@QAE@AAVCThing@@@Z
// Ported 2026-11-16 onto the shared engine/CTCBase.h: the local base model CTCBase (which bound ??0CTCBase@@QAE@PAVCThing@@@Z to 0x00686800) is gone;
//   the base call is ??0CTCBase@@QAE@AAVCThing@@@Z and this constructor takes CThing& as Ego_r.pdb and FableWin.pdb spell it (??0CTCFlammable@@QAE@AAVCThing@@@Z).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00780820, length 60 bytes. Manifest label "CTCHeroCentre::CTCHeroCentre" is
// propagated; vtable 0x0126B1A4 = CTCFlammable (rtti-vtables.tsv).
// Callees: CTCBase::CTCBase(CThing&) @ 0x00686800.
// Shape: Ego_r.pdb order (0x38 bytes in its debug-STL build): PDef +0xc, FirePoints (vector<NFire::CFirePoint>), Burning,
// FireDamageAfterFrame, FireResistance, FireStrength, DamageCaused, DamagePerPoint, HasFirePoint. With the retail 0xc-byte
// vector the members land at +0x10 / +0x1c / +0x20 / +0x24 / +0x28 / +0x2c / +0x30 / +0x31, which is exactly the store
// pattern. The def pointer and the vector have inline null constructors, the rest are initialisers; one zero register
// (`xor eax,eax`), every store after the vtable store, in declaration order (the float 0.0 is a dword store of eax).
// Class: the shared header's polymorphic class (FABLE_RETAIL_CTCFLAMMABLE_UNIT), so the unit's class table and its implicit destructor call what retail calls.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCFLAMMABLE_FIREPOINTS
#define FABLE_RETAIL_CTCFLAMMABLE_FRAMEUPDATE
#define FABLE_RETAIL_CTCFLAMMABLE_UNIT
#include "engine/ETCInterfaceType.h"
#include "engine/NFire_CFirePoint.h"
#include "engine/CTCFlammable.h"

CTCFlammable::CTCFlammable(CThing& thing)
    : CTCBase(thing), Burning(false), FireDamageAfterFrame(0), FireResistance(0), FireStrength(0),
      DamageCaused(0.0f), DamagePerPoint(false), HasFirePoint(false)
{
}
