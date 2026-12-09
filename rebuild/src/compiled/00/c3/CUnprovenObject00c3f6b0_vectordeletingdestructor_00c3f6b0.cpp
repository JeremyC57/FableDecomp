// CSalSw2DVoice::`vector deleting destructor'(unsigned int flags) -- slot 0 of the 2D voice vftable 0x012B5D70: destroy one object or an
//   array of 0x250-byte objects, freeing through the class operator delete when flags bit 0 is set
// Leaf: ??_ECSalSw2DVoice@@UAEPAXI@Z
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C3F6B0, 87 bytes, thiscall, `ret 4`.
// Callees: `eh vector destructor iterator' (??_M, element size 0x250, destructor ??1CSalSw2DVoice 0x00C3F630), the destructor itself
//   (0x00C3F6ED), the class operator delete / delete[] (both the inline CodaFree forwarders, 0x00C3C370).
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The compiler-generated vector deleting destructor of the class
//   whose vftable 0x012B5D70 holds it in slot 0 (its only retail reference); the SDK release objects carry the scalar ??_G form with
//   the destructor inlined. No PDB set names it. Was ??_ECUnprovenObject_00c3f6b0@@UAEPAXI@Z (NFB27 run u2b).
// Shape (family L127, as 0x00C3F0B0): VC7.1 emits the vector form only when the TU holds an array new of the class -- in retail the TU of
//   CSalPlatform::CreateSwVoices 0x00C3F800 (`new CSalSw2DVoice[n]`). The class declares no destructor
//   (FABLE_RETAIL_CSALSW2D_IMPLICIT_DTOR), so this TU also emits the implicit ??1CSalSw2DVoice 0x00C3F630 (a thin row of this file).
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator new[] / delete[]
#define FABLE_RETAIL_CSALSW2D_IMPLICIT_DTOR
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#define FABLE_RETAIL_CSALSWBUFFER_INLINE_DTOR
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#define FABLE_RETAIL_CSALPLATFORM_CREATE_SW_PASS23
#define FABLE_RETAIL_CSALSW3D_CALCPARAMS
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW2D_INITPLAY
#define FABLE_RETAIL_CSALSW2D_CREATE
#define FABLE_RETAIL_CSALSW2D_INITPARAMS
#define FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES
#include "engine/CSalSw2DVoice.h"

// An array new in the TU makes VC7.1 emit the vector deleting destructor (??_E) for the vtable, and with it the implicit destructor.
CSalSw2DVoice* NewArray_00c3f6b0(unsigned int count)
{
    return new CSalSw2DVoice[count];
}
