#pragma optimize("t", on)
// Leaf: ?CEngineSceneMap_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// wfr3 C01 (u23): the +0x18 member is the STLport std::vector<CCountedPointer<CEngineSceneGrid> > (FableWin.pdb
//   ??1?$vector@V?$CCountedPointer@VCEngineSceneGrid@@@@V?$allocator@V?$CCountedPointer@VCEngineSceneGrid@@@@@std@@@std@@QAE@XZ, the
//   landed 0x00B97AF0 self); its destructor is called out of line (FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE, declaration only), where a
//   free __fastcall stand-in DestructMember_00b97af0 named it before.
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#include "engine/CCountedPointer.h"
class CEngineSceneGrid;
extern void __fastcall CEngineSceneMap_Destruct(void* map);
void* __fastcall CEngineSceneMap_CompositeScalarDeletingDestructor(void* map, int, unsigned int flags)
{
    reinterpret_cast<std::vector<CCountedPointer<CEngineSceneGrid> >*>(static_cast<unsigned char*>(map) + 24)->std::vector<CCountedPointer<CEngineSceneGrid> >::~vector();
    CEngineSceneMap_Destruct(map);
    if (flags & 1)
        operator delete(map);
    return map;
}
