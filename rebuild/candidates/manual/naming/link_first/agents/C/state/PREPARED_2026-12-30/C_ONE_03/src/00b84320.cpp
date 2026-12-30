// Leaf: ?RenderListTwoPass@CEngineSubPrimitiveRenderer@@AAEXABV?$CArray@VCSortElement@CEngineSubPrimitiveRenderer@@@@W4ERenderPassType@@1@Z
// CEngineSubPrimitiveRenderer::RenderListTwoPass(CRetailEntryVector*, void*, void*) -- for every 8-byte entry of the vector, walk its sub-primitive chain twice: first rendering only the sub-primitives flagged for the first pass with the first params, then every sub-primitive with the second params
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B84320, length 100 bytes (+ int3 padding).
// Callees: virtual slot 5 (+0x14) of each sub-primitive's manager (+0x14 of it; arguments: the sub-primitive, the params).
// Model reused from the landed sibling CEngineSubPrimitiveRenderer::RenderList @ 0x00B842D0 (same vector, entry and chain).
// Shape: a `__stdcall` static (`ret 0Ch`); the count (`sub ; sar 3`) is taken once into ebp, the index runs in ebx, the
// vector is re-read from its stack slot at each outer iteration; both chain walks are do/while (no entry null test),
// the head is kept in esi for the second walk and the first walk runs in edi; the pass flag is bit 2 of the byte at +4.
// `this` is not used, so the engine header (engine/CEngineSubPrimitiveRenderer.h) is not needed.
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
    void RenderListTwoPass(const CArray<CSortElement>& list, ERenderPassType firstPass, ERenderPassType secondPass);
};
void CEngineSubPrimitiveRenderer::RenderListTwoPass(const CArray<CSortElement>& list, ERenderPassType firstPass, ERenderPassType secondPass)
{
    unsigned long count = list.size();
    for (unsigned long i = 0; i < count; ++i) {
        CEngineSubPrimitiveBase* first = list[i].Primitive;
        CEngineSubPrimitiveBase* sub = first;
        do {
            if (sub->RenderFlags & 4)
                sub->Manager->RenderSubPrimitive(*sub, firstPass);
            sub = sub->NextSubPrimitive;
        } while (sub);
        sub = first;
        do {
            sub->Manager->RenderSubPrimitive(*sub, secondPass);
            sub = sub->NextSubPrimitive;
        } while (sub);
    }
}
