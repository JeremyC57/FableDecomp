#pragma optimize("t", on)
// Leaf: ?CTCSmokeGenerator_CompositeScalarDeletingDestructor@@YIPAXPAXHI@Z
// wfr3 C01 (u17): the +0x10 member is the STLport std::vector<CTCSmokeGenerator::CGenerationPos> (FableWin.pdb
//   ??1?$vector@VCGenerationPos@CTCSmokeGenerator@@V?$allocator@VCGenerationPos@CTCSmokeGenerator@@@std@@@std@@QAE@XZ, the landed
//   0x00722EB0 self); its destructor is called out of line (FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE, declaration only), where a free
//   __fastcall stand-in DestructMember_00722eb0 named it before. The base destructor is engine/CTCBase.h's ~CTCBase (0x00686830).
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#include "stlport/fable_containers.h"
#define FABLE_RETAIL_CTCBASE
#include "engine/CTCBase.h"
class CTCSmokeGenerator {                  // no engine header: only the nested element class the vector names
public:
    class CGenerationPos;
};
void* __fastcall CTCSmokeGenerator_CompositeScalarDeletingDestructor(void* generator, int, unsigned int flags)
{
    reinterpret_cast<std::vector<CTCSmokeGenerator::CGenerationPos>*>(static_cast<unsigned char*>(generator) + 16)->std::vector<CTCSmokeGenerator::CGenerationPos>::~vector();
    ((CTCBase*)(generator))->CTCBase::~CTCBase();
    if (flags & 1)
        operator delete(generator);
    return generator;
}
