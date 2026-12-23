// CFloatReverbParameterTranslator::CFloatReverbParameterTranslator() -- no reverb constants yet
// Leaf: ??0CFloatReverbParameterTranslator@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C77770, thiscall, returns `this`; clears +0x28.
// Name: GameCODA SDK 2.10, the constructor of the class at +0x260 of CFloatReverbEngine (one source, descriptive line); called by 0x00C6AFC0 only.
#define FABLE_RETAIL_PASS22_FLOATREVERB_CREATE
#define FABLE_RETAIL_CFLOATREVERBPARAMETERTRANSLATOR_CTOR
#include "engine/CFloatReverbParameterTranslator.h"

CFloatReverbParameterTranslator::CFloatReverbParameterTranslator()
    : m_pReverbConstants(0)
{
}
