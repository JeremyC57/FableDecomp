// CSalSwFilter::CSalSwFilter() -- an idle software-voice filter: the new parameters zeroed and copied into the current ones, empty
//   history (m_fZ0 / m_fZ1), no fade in progress
// Leaf: ??0CSalSwFilter@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C6B9A0, 37 bytes, thiscall, returns `this`. No callees.
// Retail caller: ??0CSalSwBaseVoice 0x00C5B1F2 only (the counted loop over m_Filter[2] at +0xDC).
// Name: one-source (GameCODA SDK 2.10). CODAApi.lib Release SalSwFilter.obj defines ??0CSalSwFilter@@QAE@XZ as a 37-byte COMDAT
//   byte-identical to retail (sdkcmp2), and the SDK ??0CSalSwBaseVoice calls it at the same place. No PDB set names it. Was the
//   descriptive stand-in ??0CStateVariableFilter@@QAE@XZ (NFB27 run u2a).
// Shape: the new parameters are zeroed (fF, fG, fQ), then `m_Params = m_NewParams;` -- VC7.1 forwards the known zeros through the
//   inlined struct assignment, which gives retail's copied `this` (edx) and copied zero (esi) and schedules the current triple first.
#define FABLE_RETAIL_CSALSWFILTER_CTOR
#include "engine/CSalSwFilter.h"

CSalSwFilter::CSalSwFilter()
{
    m_NewParams.fF = 0.0f;
    m_NewParams.fG = 0.0f;
    m_NewParams.fQ = 0.0f;
    m_Params = m_NewParams;
    m_fZ0 = 0.0f;
    m_fZ1 = 0.0f;
    m_nFadeSamples = 0;
}
