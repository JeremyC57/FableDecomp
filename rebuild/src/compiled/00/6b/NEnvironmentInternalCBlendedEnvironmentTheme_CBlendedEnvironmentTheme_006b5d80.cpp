// Leaf: ??1CBlendedEnvironmentTheme@NEnvironmentInternal@@QAE@XZ
// Flags: /O2 /Oy /W3
#include "engine/CBlendedEnvironmentTheme.h"

inline NEnvironmentInternal::CBlendedEnvironmentTheme::~CBlendedEnvironmentTheme()
{
}

namespace {
// Fidelity: scaffolding, not retail. Keep the compiler's ordinary pick-any destructor copy available.
#ifdef _MSC_VER
#pragma auto_inline(off)
#endif
void EmitBlendedEnvironmentThemeDestructor(NEnvironmentInternal::CBlendedEnvironmentTheme& theme)
{
    theme.~CBlendedEnvironmentTheme();
}
#ifdef _MSC_VER
#pragma auto_inline(on)
#endif
}
