// Leaf: ?SetPosition@CCodaPlayback@@UAEXABVC3DVector@@@Z
// Flags: /O2 /Oy /W3 /EHsc
// Descriptive: Playback table 012B4034 slot 7. See PROOF.md for old bindings.
#define FABLE_RETAIL_C3DVECTOR_LIBPK_IMPLICIT_COPY_PASS23
#define FABLE_RETAIL_C3DVECTOR_SWAPYZ
#include "engine/CodaPositionApi.h"
#include "engine/C3DVector.h"
#define FABLE_RETAIL_LIBPK_POOL_ELEMENTS_PASS33
#include "libpk/CCodaPlayback.h"
#include "libpk/PKCProtectionInstance.h"
extern PKCCriticalSection g_soundLock;

static inline void AssignCodaVector(CVECTOR& dest, const C3DVector& src)
{
    dest.x=src.X;
    dest.y=src.Y;
    dest.z=src.Z;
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
