// CCodaContext::SetCoords(CCOORDINATES coords) -- the direction of the z axis: -1 for the right-handed system, 1 for the left-handed one; a change marks the sources for an update
// Leaf: ?SetCoords@CCodaContext@@QAEXW4CCOORDINATES@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C3D310, 69 bytes, thiscall `ret 4`. Its caller is CODA_SetCoordinateSystem 0x00C33600.
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaContext.obj ?SetCoords@CCodaContext@@QAEXW4CCOORDINATES@@@Z: the same instructions; its members lie 8 bytes
//   further on (m_fZAxis, m_ffUpdate); one source.
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODACONTEXT_SETTINGS
#include "engine/CCodaContext.h"

void CCodaContext::SetCoords(CCOORDINATES coords)
{
    float axis = coords == C_COORDS_RHS ? -1.0f : 1.0f;
    if (axis != m_fZAxis) {
        m_fZAxis = axis;
        m_ffUpdate |= 0xbf8000;
    }
}
