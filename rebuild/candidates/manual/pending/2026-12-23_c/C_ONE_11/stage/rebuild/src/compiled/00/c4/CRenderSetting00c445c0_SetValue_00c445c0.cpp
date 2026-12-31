// Leaf: ?SetPan@CCoda2DSource@@QAEXM@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C445C0, length 36 bytes.
// Callees: none. Shape: `fucompp ; fnstsw ax ; test ah,44h ; jnp` is the float `!=` (unordered counts as different), the float is copied as a dword through eax,
// CCoda2DSource::SetPan(float fPan) -- sets the pan and marks it changed (GameCODA SDK 2.10, Coda2DSource.obj)
#define FABLE_RETAIL_CCODA2DSOURCE_SETPAN_ONE
#define FABLE_RETAIL_PASS22_CCODACONTEXT_CREATE
#include "engine/CCoda2DSource.h"

void CCoda2DSource::SetPan(float fPan)
{
    if (m_2D.fPan != fPan) {
        m_2D.fPan = fPan;
        m_Params.ffUpdate |= 0x200;
    }
}
