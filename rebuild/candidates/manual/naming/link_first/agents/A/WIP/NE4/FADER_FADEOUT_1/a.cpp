#define FABLE_RETAIL_CRAMPEDPARAM_GETVALUE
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
