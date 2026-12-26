// CEnginePrimitiveManagerFlareSprites::~CEnginePrimitiveManagerFlareSprites() -- releases the flare-test vertex shader, clears and frees the vertex-buffer map, then the root destructor
// Leaf: ??1CEnginePrimitiveManagerFlareSprites@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCE160, length 115 bytes.
// Callees: the shader data's virtual slot 0 (scalar deleting destructor, flag 1) when its count (+0x10) drops to zero,
// 0x00BCE4B0 the map tree's `_M_erase(root)`, 0x00BFEA14 free (the header node), 0x0099A300 ~CBaseClassNonCopyable (tail jump).
// Vtables: 0x012A6C18 CEnginePrimitiveManagerFlareSprites, 0x0129B3D0 CVertexShader, 0x0129A030 CShaderBase.
// Shape: this destructor is the class's own (it stores 0x012A6C18); those of CEnginePrimitiveManagerSprites, CEnginePrimitiveManager
// and CEnginePrimitiveRenderUtil are implicit and store nothing. Members go in reverse order: the shader (its vtable, the release of
// its data, CShaderBase's vtable), then the STLport map (clear() when the count is not zero, the null-tested free of the header).
#define FABLE_RETAIL_CSHADERBASE_PROTECTED
#define FABLE_RETAIL_VT_CENGINEPRIMITIVEMANAGERFLARESPRITES
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERFLARESPRITES_TYPED_MEMBERS
#define FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS   // the bases' destructors are implicit and store no vftable
#define FABLE_RETAIL_SHADER_GETDEBUGNAME_BASE                // CVertexShader: slot 1 is CShaderBase's
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY              // _M_erase is row 0x00BCE4B0
#include "engine/CEnginePrimitiveManagerFlareSprites.h"

CEnginePrimitiveManagerFlareSprites::~CEnginePrimitiveManagerFlareSprites()
{
}
