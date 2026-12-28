// CSalSw2DVoice::CSalSw2DVoice() -- constructor of the GameCODA software 2D voice: the CSalSwBaseVoice constructor (0x00C5B1A0, called
//   directly: the empty CSalSwVoice constructor is expanded), the vftable 0x012B5D70, the frame buffer m_FrameBuffer at +0x1F0
//   (??0CSalSwBuffer 0x00C5D0A0)
// Leaf: ??0CSalSw2DVoice@@QAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F760, 77 bytes, thiscall, returns `this` (EH frame; unwind funclet 0x01215220 jumps
//   to the implicit ??1CSalSwVoice 0x00C3F620).
// Callees: ??0CSalSwBaseVoice@@QAE@XZ 0x00C5B1A0, ??0CSalSwBuffer@@QAE@XZ 0x00C5D0A0.
// Retail references: the call at 0x00C3F9A4 (row 0x00C3F970) and the vector-constructor argument of CSalPlatform::CreateSwVoices
//   0x00C3F800, which already binds the address under this name.
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The constructor that stores the 2D voice vftable 0x012B5D70 (slots
//   1 / 17 / 22 are the landed ?Create / ?InitPlay / ?InitParams@CSalSw2DVoice). GameCODA SDK 2.10 CODAApi.lib Release SalPlatform.obj
//   carries ??0CSalSw2DVoice@@QAE@XZ (29 bytes) with the same three relocations in the same order (??0CSalSwBaseVoice,
//   ??_7CSalSw2DVoice, ??0CSalSwBuffer) but no C++ EH frame (R-NFB26-1). No PDB set names it. Was the propagated stand-in
//   ??0CAIStateGroupBase@@QAE@XZ (T3 nf334, released by R-NFB25-4; NFB27 run u2a).
// The translation unit also emits the inline constructor and the implicit destructors of the base CSalSwVoice byte-equal to retail: ??0CSalSwVoice 0x00C3F600 and
//   ??_GCSalSwVoice 0x00C3F640 (thin rows of this file).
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
#define FABLE_RETAIL_CSALSWBUFFER_STATIC_CTOR_PASS30
#define FABLE_RETAIL_CSALSWBASEVOICE_CTOR
#define FABLE_RETAIL_CSALSWVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CSALSW2D_INITPLAY
#define FABLE_RETAIL_CSALSW2D_CREATE
#define FABLE_RETAIL_CSALSW2D_INITPARAMS
#define FABLE_RETAIL_CSALSW2D_SLOT_OVERRIDES
#define FABLE_RETAIL_CSALSWVOICE_INLINE_CTOR
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE   // CCodaObjectBase::operator new[] / delete[]
#include "engine/CSalSw2DVoice.h"

CSalSw2DVoice::CSalSw2DVoice()
{
}

namespace {
// Fidelity: scaffolding, not retail. Slot 0 of the 2D voice's class table is the vector deleting destructor 0x00C3F6B0 (CSalPlatform::CreateSwVoices
// 0x00C3F800 has `new CSalSw2DVoice[n]`); VC7.1 emits that form only in a unit with an array new of the class, else the scalar form. Never called, and static: it leaves no function in the object.
static CSalSw2DVoice* CreateVoices(unsigned int count) { return new CSalSw2DVoice[count]; }
}
