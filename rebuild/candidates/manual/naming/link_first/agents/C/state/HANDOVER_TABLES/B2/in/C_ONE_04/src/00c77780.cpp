// CFloatReverbParameterTranslator::Create(CFloatReverbConstants*) -- keeps the constants at +0x28.
// Leaf: ?Create@CFloatReverbParameterTranslator@@QAEXPAVCFloatReverbConstants@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C77780.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#include "engine/CFloatReverbParameterTranslator.h"

void CFloatReverbParameterTranslator::Create(CFloatReverbConstants* pConstants)
{
    m_pReverbConstants = pConstants;
}
