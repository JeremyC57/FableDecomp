// CSalSwBaseVoice::StereoFilter(short* psData, unsigned int nSamples, unsigned int nChannel) -- run the voice's filter for one channel over a block of 16-bit samples when that channel's filter is active (status 0x60000 for channel 0, 0x180000 for channel 1): ProcessLP while the low-pass bits (0xA0000) are set, else ProcessEQ
// Leaf: ?StereoFilter@CSalSwBaseVoice@@AAEXPAFII@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C5AFC0, length 105 bytes (+ int3 padding); `ret 0Ch`.
// Name: GameCODA 2.10 SDK symbol (CODAApi.lib / CODAApiDbg.lib SalSwBaseVoice.obj, private); one source (no Ego_r / FableWin /
//   Ego_d entry), so rebuild/oracles/descriptive_names.tsv carries it (basis: GameCODA SDK symbol). Supersedes the descriptive
//   CSoftwareVoice::ApplyFilter.
// Definition: out of line, as the SDK's: the release SalSwBaseVoice.obj holds it in a NODUPLICATES COMDAT (selection 1, 105 bytes),
//   not a pick-any inline. The body is the one engine/CSalSwBaseVoice.h carries under FABLE_RETAIL_SAL_SW_BASE_VOICE_UPDATE_INLINES_PASS30
//   (B's Update 0x00C5B7C0 emits that copy; pk-checked EQ to this row), so this row does not define that macro.
// Callees: CSalSwFilter::ProcessLP 0x00C6BAE0 (0x00C5B003) / ProcessEQ 0x00C6B9D0 (0x00C5B020) on m_Filter[nChannel] (+0xDC, 0x24 each).
//   Caller: CSalSwBaseVoice::Update 0x00C5BAA0.
// Shape: a two-case switch (`sub eax,0 ; je` / `dec eax ; jne`) into one shared `setne dl` bool; the low-pass test
//   reuses the status still in eax. The first call (fall-through) is ProcessLP.
#define FABLE_RETAIL_PASS22_CSALSW_CALCPARAMS
#define FABLE_RETAIL_CSALSWBUFFER_ISEMPTY
#define FABLE_RETAIL_CSALSW_UPDATE_PASS30
#include "engine/CSalSwBaseVoice.h"

void CSalSwBaseVoice::StereoFilter(short* psData, unsigned int nSamples, unsigned int nChannel)
{
    bool bFilterActive;
    switch (nChannel) {
    case 0: bFilterActive = (m_ffStatus & 0x60000) != 0; break;
    case 1: bFilterActive = (m_ffStatus & 0x180000) != 0; break;
    default: bFilterActive = false; break;
    }
    if (bFilterActive) {
        if (IsLPFiltering()) {
            m_Filter[nChannel].ProcessLP(psData, nSamples);
        } else {
            m_Filter[nChannel].ProcessEQ(psData, nSamples);
        }
    }
}
