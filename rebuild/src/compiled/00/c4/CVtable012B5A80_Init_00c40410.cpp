// CCodaListener::Create() -- mark the listener as created and set its vectors: position and velocity 0, front z, top y, right x
// Leaf: ?Create@CCodaListener@@QAE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C40410, 62 bytes, thiscall, plain `ret`. Its caller is CCodaContext::CreateListener 0x00C3DCD0.
// Name: GameCODA 2.10 SDK CODAApi.lib, CodaListener.obj ?Create@CCodaListener@@QAE_NXZ, called from the same place (one source).
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODALISTENER_LIFETIME
#define FABLE_RETAIL_CCODAOBJECT_CTOR
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"

bool CCodaListener::Create()
{
    m_ffUpdate &= 0x7fffffff;
    m_vPosition.x = m_vPosition.y = m_vPosition.z = 0.0f;
    m_vVelocity.x = m_vVelocity.y = m_vVelocity.z = 0.0f;
    m_vFront.Set(0.0f, 0.0f, 1.0f);
    m_vTop.Set(0.0f, 1.0f, 0.0f);
    m_vRight.Set(1.0f, 0.0f, 0.0f);
    return true;
}
