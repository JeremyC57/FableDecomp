// CLocalDetailPrimitiveMeshZSpriteBatch::RelocateData(long handle, void* oldData, void* newData, long size) -- after the landscape memory manager moved a block: rebase whichever of the batch's two block pointers (+0x38 vertex, else +0x3c index) lay inside the moved range, then re-send the batch's primitive description to the renderer
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BFA8A0, length 128 bytes (CMovableResource vtable slot 1; the catalog
//         name is the slot, "vfunc_1").
// Leaf: ?RelocateData@CLocalDetailPrimitiveMeshZSpriteBatch@@UAEXJPAX0J@Z
// Callees: CLocalDetailPrimitiveMeshZSpriteBatch::SetupPrimitiveDesc() @ 0x00BF9FA0 (a 0x50-byte CAddPrimitiveDesc
//          returned by hidden pointer), the engine's primitive update @ 0x00B32000 (engine 0x01436E80, `this` of a
//          two-argument thiscall: the handle at +0x48 and the description).
// Shape: an inline range test (null, `>= old`, `< old + size`, unsigned) and an inline rebase that tests for null
// again (`p - old + new`); the second pointer is tried only when the first was not in range. The block argument
// is unused.
// P4A_R11B2: the self is the virtual override of CLocalDetailPrimitiveBase slot 1 at vftable 0x012A82D8 (Ego_r + FableWin
//   ?RelocateData@CLocalDetailPrimitiveMeshZSpriteBatch@@UAEXJPAX0J@Z; anchor 0x00BDF700 ?RelocateData@CLocalDetailPrimitiveBase@@UAEXJPAX0J@Z):
//   the PDB's (long, void*, void*, long), as the landed CWaterPatchMesh override (was void*, char*, char*, unsigned long); the range test and the
//   rebase read the two bases as char*.
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
#include "engine/CEnginePrimitiveRenderer.h"                // UpdateRepeatedZSprite 0x00B32000 (Ego_r.pdb + FableWin.pdb; LF3 2026-12-19)
namespace NEnginePrimitiveManagerRepeatedZSprites { struct CAddPrimitiveDesc { unsigned char _body[0x50]; }; }
using NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc;
class CEnginePrimitiveHandle { public: void* __vftable; void* Data; };
namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80 (the engine's primitive-renderer component; Codex name fix 2026-11-10)
// LF3 link-first (2026-12-19): the update call spells the shared header's CEnginePrimitiveRenderer::UpdateRepeatedZSprite (was a local
// CEngine_01436e80::UpdatePrimitive view), and SetupPrimitiveDesc its private PDB spelling with the namespaced CAddPrimitiveDesc.
inline bool IsInBlock(const char* p, const char* base, unsigned long size)
{
    return p && p >= base && p < base + size;
}
inline void Rebase(char*& p, const char* oldBase, char* newBase)
{
    if (p)
        p = p - oldBase + newBase;
}
struct CLocalDetailPrimitiveMeshZSpriteBatch {
    virtual void v00();
    virtual void RelocateData(long handle, void* oldData, void* newData, long size);
    unsigned char          _pad04[0x34];
    char*                  m_pVertexBlock;         // +0x38
    char*                  m_pIndexBlock;          // +0x3c
    unsigned char          _pad40[8];
    CEnginePrimitiveHandle m_handle;               // +0x48
private:
    CAddPrimitiveDesc SetupPrimitiveDesc();        // 0x00BF9FA0 ?SetupPrimitiveDesc@CLocalDetailPrimitiveMeshZSpriteBatch@@AAE?AUCAddPrimitiveDesc@NEnginePrimitiveManagerRepeatedZSprites@@XZ
};

void CLocalDetailPrimitiveMeshZSpriteBatch::RelocateData(long, void* oldData, void* newData, long size)
{
    char* oldBase = static_cast<char*>(oldData);
    char* newBase = static_cast<char*>(newData);
    if (IsInBlock(m_pVertexBlock, oldBase, size))
        Rebase(m_pVertexBlock, oldBase, newBase);
    else if (IsInBlock(m_pIndexBlock, oldBase, size))
        Rebase(m_pIndexBlock, oldBase, newBase);
    NEngineInternal::GPPrimitiveRenderer->UpdateRepeatedZSprite(m_handle, SetupPrimitiveDesc());
}