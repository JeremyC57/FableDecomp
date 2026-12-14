// Leaf: ??0CQuadHolder@@QAE@XZ
// Flags: /O2 /Oy /W3
// Descriptive: the CSoundPosition and two ranges inside the event position holder.
#define FABLE_RETAIL_LIBPK_SOUND_RANGES_PASS33
#define FABLE_RETAIL_CSOUNDEVENT_LAYOUT_PASS32
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#include "libpk/CSoundPosition.h"

CQuadHolder::CQuadHolder()
    : Value(), m_mode(0), Distance(1.0f,10.0f), Fade(0.0f,0.0f), Reserved24(0),
      m_pan(0.0f), m_baseGain(1.0f), m_userGain(1.0f), m_basePitch(1.0f), m_userPitch(1.0f),
      Flags(0), Reserved3e(0)
{
}
