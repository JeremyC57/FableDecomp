// Leaf: ?CEnginePrimitiveManagerWeatherMask_scalar_deleting_destructor@@YIPAXPAVCEnginePrimitiveManagerWeatherMask@@HI@Z
#include "engine/CBaseClassNonCopyable.h"
class CEnginePrimitiveManagerWeatherMask : public CBaseClassNonCopyable {
    friend void* __fastcall CEnginePrimitiveManagerWeatherMask_scalar_deleting_destructor(CEnginePrimitiveManagerWeatherMask* mask, int edx_unused, unsigned int flags);   // the base destructor is protected
};

void operator delete(void*);

void* __fastcall CEnginePrimitiveManagerWeatherMask_scalar_deleting_destructor(CEnginePrimitiveManagerWeatherMask* mask, int edx_unused, unsigned int flags)
{
    mask->CBaseClassNonCopyable::~CBaseClassNonCopyable();
    if (flags & 1)
        operator delete(mask);
    return mask;
}