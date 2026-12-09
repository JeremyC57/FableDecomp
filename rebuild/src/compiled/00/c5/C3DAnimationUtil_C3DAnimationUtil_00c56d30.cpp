// CSalOutputDsReverb::CSalOutputDsReverb() -- the base constructor ??0CSalOutputDs (0x00C572F0), then this class's vftable 0x012B8D98.
// Leaf: ??0CSalOutputDsReverb@@QAE@XZ
// Flags: /Ob1
// /Ob1 (NFB36 run ob1, D-NFB35-5): the CSalOutputDsReverb unit's flag (row 0x00C56D60 carries it; retail's unit did not auto-inline). The leaf
//   is the same 18 bytes with and without it; with it this TU's pick-any ??_GCSalOutputDsReverb is retail's 30-byte call form (EQ at 0x00C56E40).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56D30, 18 bytes. Caller: CSalPlatform::CreateSwDirectSound 0x00C3EC80 (the reverb output stream).
// Name: one source, the SDK. GameCODA SDK 2.10 CODAApi.lib Release/SalOutputDsReverb.obj defines ??0CSalOutputDsReverb@@QAE@XZ: 18 / 18 bytes, 7 / 7
//   instructions, 0 structural differences; it calls ??0CSalOutputDs, as retail calls 0x00C572F0. Resolves T3 nf372 (identity). Was ??0C3DAnimationUtil@@QAE@XZ
//   (a propagated label; Ego_r's C3DAnimationUtil is not this class).
// Model (NFB35 run ds3): engine/CSalOutputDs.h. This translation unit also emits ??_7CSalOutputDsReverb@@6B@ and ??_GCSalOutputDsReverb@@UAEPAXI@Z (row 0x00C56E40).
// The two inline-member opt-ins of account B's headers (as row 0x00C57310 has them): the base destructors are inline, so this TU's pick-any
// copies of ??1CCodaObjectBase / ??_GCCodaObjectBase equal retail's (0x00C3C830 / 0x00C3C840) and ??1CSalOutput is defined, not an undefined external.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOutputDs.h"

CSalOutputDsReverb::CSalOutputDsReverb()
{
}
