// Leaf: ?RenderList@CEngineSubPrimitiveRenderer@@AAEXABV?$CArray@VCSortElement@CEngineSubPrimitiveRenderer@@@@W4ERenderPassType@@@Z
// CEngineSubPrimitiveRenderer::RenderList(CRetailEntryVector* list, void* params) -- for every 8-byte entry of the vector, walk the sub-primitive chain from its second word (+0x10 links) and render each through its manager's virtual slot 5 with the params
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B842D0, length 69 bytes.
// Callees: virtual slot 5 (+0x14) of the sub-primitive's manager (+0x14 of it; arguments: the sub-primitive, the params). Shape: the count (`sub ; sar 3`) is taken
// once into edi, the index runs in ebp, the vector is re-read from the stack at each outer iteration (`jmp` into the loop with the first read hoisted), the
// params stay in ebx; no `this` (a `__stdcall` static), `ret 8`.
#define FABLE_RETAIL_CENGINESUBPRIMITIVEBASE_RENDERER_FRIEND
#define FABLE_RETAIL_CARRAY
#include "engine/CArray.h"
class CEngineSubPrimitiveBase;
enum ERenderPassType { };
#include "engine/CEnginePrimitiveManager.h"
#include "engine/CEngineSubPrimitiveBase.h"
class CEngineSubPrimitiveRenderer { public:
    class CSortElement { public: unsigned long SortValue; CEngineSubPrimitiveBase* Primitive; };
private:
    void RenderList(const CArray<CSortElement>& list, ERenderPassType pass);
};
void CEngineSubPrimitiveRenderer::RenderList(const CArray<CSortElement>& list, ERenderPassType pass)
{
    unsigned long count = list.size();
    for (unsigned long i = 0; i < count; ++i) {
        CEngineSubPrimitiveBase* sub = list[i].Primitive;
        do {
            sub->Manager->RenderSubPrimitive(*sub, pass);
            sub = sub->NextSubPrimitive;
        } while (sub);
    }
}
