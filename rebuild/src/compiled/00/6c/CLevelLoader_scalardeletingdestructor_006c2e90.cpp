#pragma optimize("t", on)
// Leaf: ?CLevelLoader_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CLEVELLOADER
#include "engine/CLevelLoader.h"
#include "stlport/fable_containers.h"
// Binder respell (LF21_LISTDTOR_1): the member destructor call on ObjectList (+0x14, Ego_r.pdb list<CCountedPointer<CLevelLoader::CObject> >) now
//   names STLport's ~list (0x006C2D20) through an explicit-specialization declaration (no body emitted here) instead of the made-up
//   ?DestructMember_006c2d20@@YIXPAX@Z; leaf bytes unchanged (RELOCATION_MATCH before and after).
typedef std::list<CCountedPointer<CLevelLoader::CObject>, std::allocator<CCountedPointer<CLevelLoader::CObject> > > CLevelLoaderObjectList;
template<> std::list<CCountedPointer<CLevelLoader::CObject>, std::allocator<CCountedPointer<CLevelLoader::CObject> > >::~list();   // 0x006C2D20
extern void __fastcall CLevelLoader_Destruct(void* loader);
void* __fastcall CLevelLoader_CompositeScalarDeletingDestructor(void* loader, int, unsigned int flags)
{
    reinterpret_cast<CLevelLoaderObjectList*>(static_cast<unsigned char*>(loader) + 20)->~CLevelLoaderObjectList();
    CLevelLoader_Destruct(loader);
    if (flags & 1)
        operator delete(loader);
    return loader;
}
