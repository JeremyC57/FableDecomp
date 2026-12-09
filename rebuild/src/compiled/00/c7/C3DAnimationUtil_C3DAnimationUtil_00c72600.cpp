// C3DAnimationUtil::C3DAnimationUtil() -- constructor of a GameCODA voice class derived from CSalBaseVoice: the base constructor, then this class's vtable 0x012BEE40
// Leaf: ??0C3DAnimationUtil@@QAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C72600, oracle length 18 bytes.
// Retail bytes:  push esi ; mov esi,ecx ; call ??0CSalBaseVoice@@QAE@XZ (0x00C59BA0) ; mov dword ptr [esi],012BEE40h ; mov eax,esi ; pop esi ; ret
// Self: unchanged. C3DAnimationUtil is a generated "repeated body shape" stand-in name (T3 nf285 holds its identity: the vtable
//   0x012BEE40 has 20 slots, the CSalBaseVoice ones in 4-7 / 10 / 12 / 17 / 18 and this class's overrides elsewhere: the OpenAL
//   voice of the 0x00C72xxx module).
// NFB26 run u1 (calls-only port, R-NFB24-1): the base class is engine/CSalBaseVoice.h's CSalBaseVoice in place of the row-local
//   CCodaVoice stand-in, so the base-constructor call spells ??0CSalBaseVoice@@QAE@XZ (was ??0CCodaVoice@@QAE@XZ, vendor naming wave V1).
//   The stand-in vftable this TU emits carries the CSalBaseVoice-level slots only (the class's own overrides are not modelled); the
//   implicit destructor it emits calls ??1CSalBaseVoice@@UAE@XZ.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#include "engine/CSalBaseVoice.h"

struct C3DAnimationUtil : CSalBaseVoice {
    C3DAnimationUtil();
};

C3DAnimationUtil::C3DAnimationUtil()
    : CSalBaseVoice()
{
}
