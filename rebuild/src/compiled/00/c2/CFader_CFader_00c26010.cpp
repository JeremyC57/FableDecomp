// CFader::CFader(float timeStep) -- set the update period, start silent (level 0, state 2) with an unwrapped parameter, then reset the parameter to 0 and give the tail wait time and both fade times their 250 default
// Leaf: ??0CFader@@QAE@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C26010, 72 bytes (`ret 4`, returns this). Descriptive names (no PDB covers the
//   libpk audio library): the manifest's "CWideString_ConstructFromResourceId" is propagated. The fader is the
//   0x50-byte member the panel keeps at +0x7D8.
// Callees: CFader::SetValue @ 0x00C25FF0 (`m_param.SetTarget(value, 0, time)`, landed as "ConstructString"),
//   SetTailWaitTime @ 0x00C25E80, SetFadeOutTime @ 0x00C25E50, SetFadeInTime @ 0x00C25E20.
// Shape: the member stores follow declaration order (+0, +4, the parameter's angle flag +0x38, +0x3C, +0x4C) with the
//   two zero pushes for SetValue scheduled between them. SetValue gets ecx untouched; after it ecx is reloaded once
//   (`mov ecx, esi`) and the three 250 setters are called back to back WITHOUT a reload: VC7.1 knows those three
//   bodies preserve ecx because they are compiled earlier in the same TU (retail's TU holds them at 0x00C25E20..
//   0x00C25E80), so they sit above the constructor under `auto_inline(off)`.
#define FABLE_RETAIL_CRAMPEDPARAM_DEFAULT_CTOR
#define FABLE_RETAIL_CFADER_STEPS
#define FABLE_RETAIL_CFADER_CTOR_DTOR
#define FABLE_RETAIL_CFADER_SETVALUE_DECL
#include "libpk/CFader.h"

#pragma auto_inline(off)
// Same-TU bodies (retail 0x00C25E20 / 0x00C25E50 / 0x00C25E80): compiled above the constructor so VC7.1 knows they
// leave ecx alone.
void CFader::SetFadeInTime(float time)
{
    if (time < m_timeStep)
        m_fadeInStep = 1.0f;
    else
        m_fadeInStep = m_timeStep / time;
}

void CFader::SetFadeOutTime(float time)
{
    if (time < m_timeStep)
        m_fadeOutStep = 1.0f;
    else
        m_fadeOutStep = m_timeStep / time;
}

void CFader::SetTailWaitTime(float time)
{
    m_tailWaitTime = time;
}
#pragma auto_inline(on)

CFader::CFader(float timeStep)
    : m_timeStep(timeStep), m_level(0.0f), m_silentTime(0.0f), m_state(2)
{
    SetValue(0.0f, 0.0f);
    SetTailWaitTime(250.0f);
    SetFadeOutTime(250.0f);
    SetFadeInTime(250.0f);
}