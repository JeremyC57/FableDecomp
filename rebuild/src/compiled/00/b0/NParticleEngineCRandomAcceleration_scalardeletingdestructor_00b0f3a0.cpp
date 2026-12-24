// Leaf: ?ScalarDeletingDestructor@CRandomAcceleration@@QAEPAXI@Z
// NParticleEngine::CRandomAcceleration::`scalar deleting destructor'(unsigned int flags) -- run the base destructor, then free the object when bit 0 of flags is set
// Retail: Fable.exe (TLC, VC7.1) @ 0x00B0F3A0, slot 0 of the class table 0x0129FC08. Callees: ~CBaseClassNonCopyable 0x0099A300, the class's operator delete 0x00AF8620.
#include "engine/CBaseClassNonCopyable.h"
struct CRandomAcceleration : public CBaseClassNonCopyable
{
    void FreeSelf();                // 0x00AF8620
    void *ScalarDeletingDestructor(unsigned int flags);
};

void *CRandomAcceleration::ScalarDeletingDestructor(unsigned int flags)
{
    CBaseClassNonCopyable::~CBaseClassNonCopyable();
    if (flags & 1)
        FreeSelf();
    return this;
}