// CSalOutputDs::GetMinBufferSamples() const -- the minimum mixer frame for a DirectSound output: 0x1180 samples. Retail slot 9 of 0x012B8DF8 and of 0x012B8D98
// (its only two references in the image: 0x012B8E1C, 0x012B8DBC).
// Leaf: ?GetMinBufferSamples@CSalOutputDs@@UBEIXZ
// Flags: none
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C56D50, 6 bytes: `mov eax,1180h ; ret`.
// Name: one source, the SDK. GameCODA SDK 2.10 CODAApi.lib Release/SalOutputDs.obj defines ?GetMinBufferSamples@CSalOutputDs@@UBEIXZ: 6 / 6 bytes, byte-identical (a pick-any COMDAT in SalOutputDs.obj and SalOutputDsReverb.obj: an in-class inline in the SDK header)
//   (NFB34 bounded compare; evidence/DS_LAYOUT_DIFFS.txt). GameCODA is in no Fable PDB. The class is the one whose vftable 0x012B8DF8 holds this slot;
//   the SDK's ??0CSalOutputDs (20 / 20 bytes) is the body that stores that table (0x00C572F0). Was ?Get@T@@QAEHXZ (shared stand-in).
// Model (NFB35 run ds1): engine/CSalOutputDs.h (new; CSalOutput from engine/CSalOutputKS.h with the retail-only slot 4). Retail member order: m_pDsBuffer +4,
//   m_pDs +8, m_outputOffset +0xC, m_outputBufferSize +0x10, m_outputFrameSize +0x14 (the SDK 2.10 CodeView has m_pDsBuffer last).
// Form: the SDK defines it in the class body; engine/CSalOutputDs.h declares it and this row defines it out of line (same symbol, same bytes; retail has this one copy).
#define FABLE_RETAIL_CSALPLATFORM_CREATE_MIXER_PASS23
#include "engine/CSalOutputDs.h"

unsigned int CSalOutputDs::GetMinBufferSamples() const
{
    return 0x1180;
}
