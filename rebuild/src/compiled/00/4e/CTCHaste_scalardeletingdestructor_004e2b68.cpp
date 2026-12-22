// CTCHaste::`scalar deleting destructor'(unsigned int) -- destroy the Multipliers map at +0x18, then the CTCBase part, and free the block when bit 0 is set
// Leaf: ?CTCHaste_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004E2B68, slot 0 of the vftable 0x012423CC. Callees: ~_Rb_tree<void*, pair<void* const, float> > 0x004DD4DB,
//   ~CTCBase 0x00686830.
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#include "stlport/fable_map.h"
#pragma optimize("s", on)
class CTCBase {
public:
    virtual ~CTCBase();   // 0x00686830
};
typedef std::_Rb_tree<void*, std::pair<void* const, float>, std::_Select1st<std::pair<void* const, float> >, std::less<void*>, std::allocator<std::pair<void* const, float> > > TMultipliersTree;
void* __fastcall CTCHaste_CompositeScalarDeletingDestructor(void* haste, int, unsigned int flags)
{
    ((TMultipliersTree*)(static_cast<unsigned char*>(haste) + 24))->~TMultipliersTree();
    ((CTCBase*)(haste))->CTCBase::~CTCBase();
    if (flags & 1)
        operator delete(haste);
    return haste;
}
