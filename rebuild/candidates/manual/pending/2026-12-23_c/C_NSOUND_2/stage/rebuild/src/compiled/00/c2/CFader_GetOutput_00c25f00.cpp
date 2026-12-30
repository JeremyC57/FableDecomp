// CFader::GetOutput() const -- the fader's output: the ramped parameter's value (wrapped into [-pi, pi) for an angle parameter) times the fade level
// Leaf: ?GetOutput@CFader@@QBEMXZ
// P5C_RD_1 (PLAN5 ruling 2): 0x0128F608 / 0x0122DEDC / 0x01238E00 are the compiler literals __real@40c90fdb / __real@00000000 / __real@3b360b61.
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25F00, 56 bytes (`ret`, result on the FPU stack). Descriptive names (no PDB
//   covers the libpk audio library): the manifest's "Radius_ApplyModifiers" is propagated. Callers: the fader's Update
//   0x00C25F40 (twice) and the panel's tail-jump forwarder 0x00C11700.
// Callees: none; CRampedParam::GetValue (out-of-line copy 0x00C0B730) is inlined in its register form (`fcom` on the
//   loaded value, no reload), and VC7.1 tail-duplicates the `fmul [ecx+4]` into the `>= pi` arm.
#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE_WRAPPED
#include "libpk/CFader.h"

float CFader::GetOutput() const
{
    return m_param.GetValue() * m_level;
}
