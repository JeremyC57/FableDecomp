// Leaf: ?ScalarDeletingDestructor@CEngineSubPrimitiveParticleGroup@@QAEPAXI@Z
// CEngineSubPrimitiveParticleGroup::`scalar deleting destructor'(unsigned int flags) -- run the base destructor, then free the object when bit 0 of flags is set
// Retail: Fable.exe (TLC, VC7.1) @ 0x00BBD480, slot 0 of the class table 0x012A5BB0. Callees: ~CBaseClassNonCopyable 0x0099A300, CEngineSubPrimitiveBase's operator delete 0x00BEB550.
#include "engine/CBaseClassNonCopyable.h"
struct CEngineSubPrimitiveParticleGroup : public CBaseClassNonCopyable
{
    void FreeSelf();                // 0x00BEB550
    void *ScalarDeletingDestructor(unsigned int flags);
};

void *CEngineSubPrimitiveParticleGroup::ScalarDeletingDestructor(unsigned int flags)
{
    CBaseClassNonCopyable::~CBaseClassNonCopyable();
    if (flags & 1)
        FreeSelf();
    return this;
}