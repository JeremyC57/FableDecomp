// Leaf: ?CTCCreatureFlyOnSpline_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
#include "stlport/fable_containers.h"
class CEnginePrimitiveHandle;
template <> std::vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> >::~vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> >();   // 0x00440C40
#pragma optimize("t", on)
class CTCBase {
public:
    virtual ~CTCBase();   // 0x00686830
};
extern void __fastcall DestructSecondMember_0075f2b0(void* member);
void* __fastcall CTCCreatureFlyOnSpline_CompositeScalarDeletingDestructor(void* spline, int, unsigned int flags)
{
    ((std::vector<CEnginePrimitiveHandle, std::allocator<CEnginePrimitiveHandle> >*)(static_cast<unsigned char*>(spline) + 20))->~vector();
    DestructSecondMember_0075f2b0(static_cast<unsigned char*>(spline) + 12);
    ((CTCBase*)(spline))->CTCBase::~CTCBase();
    if (flags & 1)
        operator delete(spline);
    return spline;
}
