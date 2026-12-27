// Leaf: ?CTCSolidToThing_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
template <> std::vector<CIntelligentPointer<CThing const>, std::allocator<CIntelligentPointer<CThing const> > >::~vector<CIntelligentPointer<CThing const>, std::allocator<CIntelligentPointer<CThing const> > >();   // 0x004DF88A
#pragma optimize("t", on)
class CTCBase {
public:
    virtual ~CTCBase();   // 0x00686830
};
void* __fastcall CTCSolidToThing_CompositeScalarDeletingDestructor(void* thing, int, unsigned int flags)
{
    ((std::vector<CIntelligentPointer<CThing const>, std::allocator<CIntelligentPointer<CThing const> > >*)(static_cast<unsigned char*>(thing) + 12))->~vector();
    ((CTCBase*)(thing))->CTCBase::~CTCBase();
    if (flags & 1)
        operator delete(thing);
    return thing;
}
