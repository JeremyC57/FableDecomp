// Leaf: ?SetPosition@CCodaPlayback@@UAEXABVC3DVector@@@Z
// Flags: /EHsc
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_SWAPYZ
#include "engine/CodaPositionApi.h"
#include "engine/C3DVector.h"
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"

extern PKCCriticalSection g_soundLock;

static inline void AssignCodaVector(CVECTOR& result, const C3DVector& value)
{
    result.x = value.X;
    result.y = value.Y;
    result.z = value.Z;
}

void CCodaPlayback::SetPosition(const C3DVector& position)
{
    PKCProtectionInstance lock(&g_soundLock);
    if (m_b3D) {
        CVECTOR coordinates;
        AssignCodaVector(coordinates, position.SwapYZ());
        CODA_3DSourceSetPosition(m_pSource, &coordinates);
    }
}
