// Leaf: ?AddObjectsToPrimitiveRenderer@CLocalDetailPrimitiveMeshZSpriteBatch@@UAEXXZ
// CLocalDetailPrimitiveMeshZSpriteBatch::AddObjectsToPrimitiveRenderer() -- replace primitive handle using current descriptor
// Retail 00bfacc0; native layout from Ego_r; no local-detail generated headers exist.
#define FABLE_RETAIL_CENGINELANDSCAPEMEMORYMANAGER
#define FABLE_RETAIL_CMOVABLERESOURCE
#define FABLE_RETAIL_LOCAL_DETAIL_RENDER_PASS29
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_TABLE
#define FABLE_RETAIL_CLOCALDETAILPRIMITIVEMESHZSPRITEBATCH_SETUPPRIMITIVEDESC_ONE
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_UPDATEREPEATED
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER_ADDREPEATED
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_ASSIGN
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_ASSIGN_FORCEINLINE   // retail expands the assignment here (0x00BFACEA..0x00BFAD3D)
namespace NEnginePrimitiveManagerRepeatedZSprites { struct CAddPrimitiveDesc; }
#include "engine/CLocalDetailPrimitiveMeshZSpriteBatch.h"
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEngineFadeDistance.h"

struct NEnginePrimitiveManagerRepeatedZSprites::CAddPrimitiveDesc {   // 80 bytes; the order and the names are those of Ego_r.pdb
    C3DBoundingSphere   BoundingSphere;             // +0x00
    C3DBoundingBox      BoundingBox;                // +0x10
    float               MaxScale;                   // +0x28
    const C3DMeshInfo*  Mesh;                       // +0x2c
    CEngineFadeDistance FadeDist;                   // +0x30
    float               FadeInStart;                // +0x38
    float               FadeInEnd;                  // +0x3c
    CObjectEntry*       ObjectEnts;                 // +0x40
    long                ObjectCount;                // +0x44
    long                AlphaRef;                   // +0x48
    bool                Persistent;                 // +0x4c
};

namespace NEngineInternal { extern CEnginePrimitiveRenderer* GPPrimitiveRenderer; }   // 0x01436E80

void CLocalDetailPrimitiveMeshZSpriteBatch::AddObjectsToPrimitiveRenderer()
{
    ZSpriteHandle = NEngineInternal::GPPrimitiveRenderer->AddRepeatedZSprite(SetupPrimitiveDesc());
}
