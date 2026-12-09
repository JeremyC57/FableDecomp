// CSalBaseVoice::~CSalBaseVoice() -- the GameCODA base voice's destructor: own vftable; unless the released bit (bit 31 of m_ffParams,
//   +0x2C) is set, Release() runs (the virtual slot 2, called directly); then the CCodaObject base destructor
// Leaf: ??1CSalBaseVoice@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3F3D0, 91 bytes (EH frame; FuncInfo 0x0136F3F4, unwind funclet 0x012151E0).
// Callees: ?Release@CSalBaseVoice@@UAEXXZ 0x00C59710, ??1CCodaObject@@UAE@XZ 0x00C4CF40 (no CSalVoice vptr store between: CSalVoice
//   declares no destructor, FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR). The unwind funclet jumps to the implicit ??1CSalVoice 0x00C3E4B0.
// Retail references: the call in ??_GCSalBaseVoice 0x00C3F470, the base-destructor call of ~CSalSwBaseVoice 0x00C3F4E0, the unwind
//   funclets 0x01215200 / 0x012162F0, and three `jmp` forwarders 0x00C564B0 / 0x00C56850 / 0x00C568E0 (derived implicit destructors).
// Name: best-evidence, slot-position (SDK 2.10 fork; body differs). The class is the one whose vftable 0x012B5C10 the body stores (the
//   table ??0CSalBaseVoice 0x00C59BA0 stores). GameCODA SDK 2.10 CODAApi.lib Release carries ??1CSalBaseVoice@@UAE@XZ (SalOpenAL.obj, 34
//   bytes) with the same statements -- the `shr eax,1Fh ; not al ; test al,1` test, the Release call, the ~CCodaObject tail -- but
//   without the C++ EH frame retail has (the SDK release objects are compiled without EH). No PDB set names it. Was
//   ??1CVtable_012B5C10@@UAE@XZ.
// Shape: the release test is written in line (R-NFB24-3: no name is invented for the inline the SDK source evidently has);
//   `(unsigned char)~(m_ffParams >> 31) & 1` gives retail's `shr eax,1Fh ; not al ; test al,1` (`!(m_ffParams >> 31)` gives
//   `test eax,eax ; js`). Release() on `this` inside the destructor is a direct call.
// This translation unit also emits the pick-any ??_GCSalBaseVoice@@UAEPAXI@Z (retail 0x00C3F470), the implicit ??1CSalVoice@@UAE@XZ
//   (0x00C3E4B0) and ??_7CSalBaseVoice@@6B@ (0x012B5C10; 19 slots, each relocation equal to the landed self of the retail slot target).
// Model: engine/CSalBaseVoice.h (shared header; opt-ins below).
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CSALVOICE_RETAIL_SLOT_ORDER
#define FABLE_RETAIL_CSALVOICE_PURE_SLOTS
#define FABLE_RETAIL_CSALVOICE_IMPLICIT_DTOR
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CSALBASEVOICE_CTOR
#define FABLE_RETAIL_CSALBASEVOICE_NO_ISCREATED
#include "engine/CSalBaseVoice.h"

CSalBaseVoice::~CSalBaseVoice()
{
    if ((unsigned char)~(m_ffParams >> 31) & 1)
        Release();
}
