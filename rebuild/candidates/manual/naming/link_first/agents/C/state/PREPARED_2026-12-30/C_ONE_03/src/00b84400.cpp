// Leaf: ?DeleteList@CEngineSubPrimitiveRenderer@@AAEXAAV?$CArray@VCSortElement@CEngineSubPrimitiveRenderer@@@@@Z
// CEngineSubPrimitiveRenderer::DeleteList(CRetailEntryVector*) -- delete every sub-primitive of every entry's chain (virtual deleting destructor), then empty the entry vector
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00B84400, length 97 bytes (+ int3 padding).
// Callees: virtual slot 0 (the scalar deleting destructor, argument 1) of each sub-primitive.
// Model reused from the landed sibling CEngineSubPrimitiveRenderer::RenderList @ 0x00B842D0 (same vector, entry and chain).
// Shape: a `__stdcall` static (`ret 4`); the count is taken once (edi), the index runs in ebp, the vector's first
// pointer is re-read every outer iteration; the chain walk is a do/while that reads the successor (esi) BEFORE the
// virtual call and has no null test before it (a plain virtual call with 1, not `delete`). The clear is the inlined
// SGI `erase(begin(), end())`: `copy(end, end, begin)` as a signed `for (n = last - first; n > 0; --n)` loop moving
// 8-byte entries (two dword moves), then `m_pLast = result`.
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
    void DeleteList(CArray<CSortElement>& list);
};
void CEngineSubPrimitiveRenderer::DeleteList(CArray<CSortElement>& list)
{
    unsigned long count = list.size();
    for (unsigned long i = 0; i < count; ++i) {
        CEngineSubPrimitiveBase* sub = list[i].Primitive;
        do {
            CEngineSubPrimitiveBase* next = sub->NextSubPrimitive;
            delete sub;
            sub = next;
        } while (sub);
    }
    list.clear();
}
