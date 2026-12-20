// CSalContext::CSalContext() -- EH-framed protected constructor of the GameCODA SAL context: its vtable (0x012B5B80) and the four
//   0x14-byte voice lists at +4, +0x18, +0x2C, +0x40, each built with ??0CCodaObjectList 0x00C3C8A0 (EH states 0..3)
// Leaf: ??0CSalContext@@IAE@XZ
// Flags: /O2 /Oy /W3 /EHsc
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C4D000, 108 bytes, thiscall, plain `ret`.
// Names (CX1 CX1_CODASALVT_1): GameCODA 2.10 SDK, one source (descriptive_names line): CODAApi.lib SalContext.obj ??0CSalContext@@IAE@XZ
//   (strong / nodup COMDAT, protected: the I access letter; 45 bytes without an EH frame, retail is the native /EHsc build of the same
//   member construction). Was ??0CAudioPlatform@@QAE@XZ on a row-local model.
// Shape: EH state 0 is entered before the first member exists (the inlined root constructor's vtable store of 0x012B5868 is dropped
//   because the derived store overwrites it), then one state per constructed list. m_ffUpdate is not initialised (retail stores nothing
//   at +0x54). The unit also emits the vftable ??_7CSalContext@@6B@ and its pick-any slot copies, identical to the homes in
//   0x00C3E2A0's unit; the unwind funclets 0x01216060..0x0121607E include this source.
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_CDTOR
#define FABLE_RETAIL_CCODAOBJECTLIST_API
#define FABLE_RETAIL_CSALCONTEXT_VTABLE
#include "engine/CSalPlatform.h"

CSalContext::CSalContext()
{
}
