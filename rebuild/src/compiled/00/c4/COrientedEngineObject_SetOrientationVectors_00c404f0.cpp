// Leaf: ?SetOrientation@CCodaListener@@QAEXABVCCodaVector@@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00C404F0, length 147 bytes (+13 int3 padding).
// Shape: an inline C3DVector `operator!=` (three `fucompp ; test ah,44h ; jp` tests, any difference takes the
// plain word loads, ors and stores through eax). C3DVector needs its user inline operator= (with the implicit one the
// flag RMW was split, 155v147).
// CCodaListener::SetOrientation(const CCodaVector& vFront, const CCodaVector& vTop) -- stores the front and top vectors and marks the orientation changed when one of them differs (GameCODA SDK 2.10, CodaListener.obj)
#define FABLE_RETAIL_PASS22_CCODA3D_CREATE
#define FABLE_RETAIL_CCODALISTENER_SETORIENTATION_ONE
#include "engine/CCodaObject.h"
#include "engine/CCodaListener.h"

static inline bool Differs(const CCodaVector& a, const CCodaVector& b)
{
    return a.x != b.x || a.y != b.y || a.z != b.z;
}

void CCodaListener::SetOrientation(const CCodaVector& vFront, const CCodaVector& vTop)
{
    if (Differs(m_vFront, vFront)) {
        m_vFront = vFront;
        m_ffUpdate |= 0x20000;
    }
    if (Differs(m_vTop, vTop)) {
        m_vTop = vTop;
        m_ffUpdate |= 0x20000;
    }
}
