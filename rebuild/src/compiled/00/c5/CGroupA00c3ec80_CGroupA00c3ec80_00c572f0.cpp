// CSalOutputDs::CSalOutputDs() -- store the vftable 0x012B8DF8 and clear m_pDs (+8), m_pDsBuffer (+4) and m_outputBufferSize (+0x10), in that order.
// Leaf: ??0CSalOutputDs@@QAE@XZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C572F0, 20 bytes, thiscall, `ret`. Callers: CSalPlatform::CreateSwDirectSound 0x00C3EC80 and ??0CSalOutputDsReverb 0x00C56D30.
// Name: one source, the SDK. GameCODA SDK 2.10 CODAApi.lib Release/SalOutputDs.obj defines ??0CSalOutputDs@@QAE@XZ: 20 / 20 bytes, 7 / 7 instructions,
//   0 structural differences. Its vftable 0x012B8DF8 holds the six SDK-identical CSalOutputDs slot bodies (run ds1). Was ??0CGroupA_00c3ec80@@QAE@XZ (stand-in).
// Model (NFB35 run ds3): engine/CSalOutputDs.h. The three stores are body assignments in retail's order (a member-initialiser list would follow the
//   declaration order, m_pDsBuffer first). This translation unit also emits ??_7CSalOutputDs@@6B@ and ??_GCSalOutputDs@@UAEPAXI@Z (row 0x00C573C0).
// The two inline-member opt-ins of account B's headers (as row 0x00C57310 has them): the base destructors are inline, so this TU's pick-any
// copies of ??1CCodaObjectBase / ??_GCCodaObjectBase equal retail's (0x00C3C830 / 0x00C3C840) and ??1CSalOutput is defined, not an undefined external.
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#define FABLE_RETAIL_CSALOUTPUTKS_INLINE_MEMBERS
#define FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR
#include "engine/CSalOutputDs.h"

CSalOutputDs::CSalOutputDs()
{
    m_pDs = 0;
    m_pDsBuffer = 0;
    m_outputBufferSize = 0;
}
