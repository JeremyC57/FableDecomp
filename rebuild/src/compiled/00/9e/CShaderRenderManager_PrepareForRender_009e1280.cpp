// CShaderRenderManager::PrepareForRender(unsigned long renderFlags) -- before a draw, push every piece of shader state whose dirty bit is set (vertex-shader constants, pixel shader, transforms, fog, lights, ambient...), steered by the draw's render flags
// NF151 (2026-11-20, q4649): in place in the existing local model, three callees move under `private:` to their Ego_r.pdb / FableWin.pdb
//   spellings ?UpdateObjectSpaceLighting@CShaderRenderManager@@AAEXK@Z (0x00989CB0), ?UpdateWorldSpaceTextureTransform@..@@AAEXXZ (0x009894B0),
//   ?UpdateObjectSpaceFogTransform@..@@AAEXXZ (0x00989540); every other landed binder (0x00BA1B00 ...) already binds them.
// Leaf: ?PrepareForRender@CShaderRenderManager@@QAEXK@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009E1280, length 411 bytes (`ret 4`).
// Callees: the CShaderRenderManager updaters named in the model (manifest labels; 0x0098A8E0 is propagated from
// C3DMeshFileXUVTangentChunk::WriteToFile and 0x00989700 duplicates 0x00989760's UpdateAmbient, so both get neutral
// names after the dirty bit that guards them).
// Layout: engine has no CShaderRenderManager header (the PDB entry is opaque padding); local model: shader state
// pointer +0x04 (its VS constant base +0x08 and a 12-byte STLport vector of 16-byte constants +0x140), the world
// transform identity flag +0x1E8, dirty flags +0x3D8.
// Shape: one `if` per dirty bit in retail order, with if/else pairs for the world/object-space texture, fog and
// lighting variants; the constant upload passes `size() > 0 ? _M_start : (T*)&vector` and size() as an unsigned
// count (a signed size gives `test edx,0FFFFFFF0h ; jg` instead of `sar ; test ; ja`). The low-byte, `ah` and dword
// flag tests are VC's own choices for the masks.
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?PrepareForRender@CShaderRenderManager@@QAEXK@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00BAA870, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (89 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?PrepareForRender@CShaderRenderManager@@QAEXK@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00BAA870, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (87 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?PrepareForRender@CShaderRenderManager@@QAEXK@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00BAA870, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (87 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?PrepareForRender@CShaderRenderManager@@QAEXK@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00BAA870, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (112 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?PrepareForRender@CShaderRenderManager@@QAEXK@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00BAA870, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (112 lines).
// Coordinator fix (pass 33 rows, route R-LNK2005-HEADER, 2026-12-14): retail emitted ?PrepareForRender@CShaderRenderManager@@QAEXK@Z
//   once per user as a pick-any COMDAT; the row defined it strongly, so Codex pass 33 row 0x00BAA870, which emits the same
//   shared-header body, gave LNK2005 in the real link. The row now takes that row's header text (its prelude below) and emits the
//   one pick-any COMDAT through an anonymous-namespace helper (GOTCHAS nf86 / nf88; form of 0x004CDAE0 / 0x008C7A70).
//   Was: a row-local model and strong definition (111 lines).
#define FABLE_RETAIL_ORIGINAL_PRIMITIVE_TO_D3D_PASS26
#define FABLE_RETAIL_C3DVECTOR_INITIALISE_SUB
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_COPY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_CONVERT
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_CINDEXBUFFER_PRIMITIVE_TYPE_PASS26
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERERSHAREDDATA_ZSPRITE
#define FABLE_RETAIL_CENGINEPRIMITIVERENDERER
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGEROCCLUSIONBASE_PREPAREOCCLUSIONTEST
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERREPEATEDZSPRITES_TYPED_PASS26
#define FABLE_RETAIL_REPEATED_SPRITE_TRANSITION_PASS33
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEREPEATEDZSPRITE_TYPED_PASS26
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEOCCLUSIONBASE
#define FABLE_RETAIL_CENGINEINTERNALPRIMITIVEBASE_ATTACHED
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_MEMBERS
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETFADED_SHADOWGUARD
#define FABLE_RETAIL_CENGINELIGHTINGMANAGER_SETFADED_SHADOWGUARD_DIRECT
#define FABLE_RETAIL_CRENDERMANAGERCORE_FORCEINLINE_HELPERS
#define FABLE_RETAIL_CENGINECAMERADESC_STRUCT
#define FABLE_RETAIL_CENGINECAMERA_POSITION
#define FABLE_RETAIL_CENGINECAMERA_ZSPRITE_ACCESSORS
#define FABLE_RETAIL_CENGINELOCALDETAILGENERATOR_ZSPRITE_PASS26
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER
#define FABLE_RETAIL_CENGINEOCCLUSIONMANAGER_OCCLUSIONTEST
#define FABLE_RETAIL_CENGINEBILLBOARDGENERATOR
#define FABLE_RETAIL_CENGINEBILLBOARDGENERATOR_RENDERBILLBOARD
#define FABLE_RETAIL_CENGINERESOURCEMANAGER
#define FABLE_RETAIL_CENGINERESOURCEMANAGER_GETSTIPLEFADETEXTURE
#define FABLE_RETAIL_CMESHDATABANKENTRY
#define FABLE_RETAIL_CMESHDATABANK_TEXTUREBANK
#define FABLE_RETAIL_CGRAPHICDATABANK_BANKFILE
#define FABLE_RETAIL_C3DBOUNDINGBOX
#define FABLE_RETAIL_C3DBOUNDINGBOX_CENTER_MIN_FIRST
#define FABLE_RETAIL_C3DBOUNDINGSPHERE
#define FABLE_RETAIL_CMESHDATABANK_BASES
#define FABLE_RETAIL_CBANKFILE_ENTRYQUERY
#define FABLE_RETAIL_C3DMESHINFO_ISLOADED
#define FABLE_RETAIL_C3DMESHINFO_GETMESH
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGBOX
#define FABLE_RETAIL_C3DMESHINFO_BOUNDINGSPHERE
#define FABLE_RETAIL_C3DMESHINFO_DETAILLEVEL
#define FABLE_RETAIL_CCOUNTEDPOINTER_DTOR_DECL_ONLY
#define FABLE_RETAIL_CPRETRANSPOSEDBONEMATRIX_SET
#define FABLE_RETAIL_CMATRIX3X4
#define FABLE_RETAIL_CMATRIX3X4_PARTICLE_POINT
#define FABLE_RETAIL_CMATRIX3X4_SPRITE_Y_PASS33
#define FABLE_RETAIL_CMATRIX3X4_ZSPRITE_SOURCE_GEOMETRY_PASS26
#define FABLE_RETAIL_CMATRIX3X4_DATA_UNION
#define FABLE_RETAIL_CMATRIX3X4_PRETRANSLATE
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY
#define FABLE_RETAIL_CMATRIX3X4_SETTRANSLATEONLY_XYZ
#define FABLE_RETAIL_CMATRIX3X4_TRANSFORMPOINT_SOURCE_DEST_SUMS
#define FABLE_RETAIL_CMATRIX3X4_POSTSCALE_XYZ
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_DIV_SPRITE_GROUP_Y_PASS33
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_GROUPED_SUM
#define FABLE_RETAIL_C3DVECTOR_DIV_ZSPRITE_OWNER_GROUP_PASS26
#define FABLE_RETAIL_CENGINEFADEDISTANCE_INLINE_CTOR
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION
#define FABLE_RETAIL_GFFASTONEOVERSQRT_ORIGINAL_UNION_SQUARE_PAREN_PASS26
#define FABLE_RETAIL_GFFASTONEOVERSQRT_HOST_BITS_PASS23
#define FABLE_RETAIL_CSCOPEDSHADERSENABLE_FORCEINLINE
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_ORIGINAL_FORMAL
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_CENGINECAMERA_PEEKWINDOW
#define FABLE_RETAIL_C3DBOUNDINGBOX_SETMINMAX
#define FABLE_RETAIL_C3DBOUNDINGSPHERE_CENTER_VALUE
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGER_GETBLOCKONLOAD
#define FABLE_RETAIL_CPRETRANSPOSEDBONEMATRIX_ZSPRITE_CONSTRUCTOR
#include "fable_compiler.h"
#include <math.h>
#pragma intrinsic(sqrt)
#include "engine/CRenderManager.h"
#include "engine/CRenderStateCaptureBlock.h"
#include "engine/CShaderRenderManager.h"
#include "engine/CScopedShadersEnable.h"
#include "engine/CScopedVertexShaderConstantLayout.h"
#include "engine/CEngineLightingManager.h"
#include "engine/CEnginePrimitiveRendererSharedData.h"
#include "engine/CEnginePrimitiveRenderer.h"
#include "engine/CEnginePrimitiveManagerRepeatedZSprites.h"
#include "engine/CEngineInternalPrimitiveRepeatedZSprite.h"
#include "engine/CEngineCamera.h"
#include "engine/CEngineLocalDetailGenerator.h"
#include "engine/CEngineOcclusionManager.h"
#include "engine/CEngineBillboardGenerator.h"
#include "engine/CEngineResourceManager.h"
#include "engine/CCountedPointer.h"
#include "engine/C3DMeshInfo.h"
#include "engine/CPreTransposedBoneMatrix.h"
#include "engine/CMatrix3x4.h"
#include "engine/C3DVector.h"
#include "engine/CTexture.h"
#include "engine/CIVCountedPointer.h"
#include "engine/CEngineRenderEnums.h"
#include "engine/GFCos.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared body out of line as a pick-any COMDAT (retail
// 0x009E1280 is that out-of-line copy). Internal to this TU; never called.
typedef void (CShaderRenderManager::*OwnerFn)(unsigned long);
OwnerFn ReferenceOwner() { return &CShaderRenderManager::PrepareForRender; }
}
