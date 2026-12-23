// CFader::FadeOut() -- starts to fade out; a fader whose parameter is at zero goes silent at once, one that is silent already stays so
// Leaf: ?FadeOut@CFader@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C25EA0, 90 bytes. One caller, CSoundEventManager::SetReverbParameters 0x00C11860, on the manager's reverb fader.
// Evidence: state 0 is the one in which CFader::Update 0x00C25F40 lowers the level, 2 is silent; the twin 0x00C25E00 (FadeIn) starts the fade in.
// Descriptive name (libpk has no PDB or RTTI); basis in rebuild/oracles/descriptive_names.tsv. CFader here is the libpk fader of libpk/CFader.h, not the
//   script class of that name in the PDBs.
// Shape: CRampedParam::GetValue is expanded, with its angle wrap; `value == 0.0f` with the value on the left.
#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE_WRAPPED
#define FABLE_RETAIL_CFADER_FADEOUT
#include "libpk/CFader.h"

void CFader::FadeOut()
{
    if (m_state != 2) {
        if (m_param.GetValue() == 0.0f) {
            m_level = 0.0f;
            m_state = 2;
        } else
            m_state = 0;
    }
}
