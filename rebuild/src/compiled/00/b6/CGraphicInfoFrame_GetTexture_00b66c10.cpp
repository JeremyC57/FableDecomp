// 00b66c10 CGraphicInfoFrame::GetTexture
// Leaf: ?GetTexture@CGraphicInfoFrame@@QBE_NPAPBVCTexture@@KK@Z
// Flags:
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CGraphicInfoFrame::GetTexture strongly out of line, so the includers that
//   emit the shared header body as a pick-any COMDAT (Codex pass 32 row 0x00BEBCA0, whose header set this row now uses) gave LNK2005 in
//   the /FORCE link. The row now includes that body and makes this object emit it out of line through an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x008C7A70).
//   Was: a local model of the frame classes and a 661-byte goto text of GetTexture (strong). The body is now the header's
//   (FABLE_RETAIL_CGRAPHICINFOFRAME_GETTEXTURE_INLINE with _GETFRAME, engine/CGraphicInfo.h), which its comment already proves against this
//   address (the out-of-line copy grades RELOCATION_MATCH with that text).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETTEXTURE_INLINE
#define FABLE_RETAIL_CGRAPHICINFOFRAME_TOUCHFRAME
#define FABLE_RETAIL_CGRAPHICINFOFRAME_GETFRAME
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHIC
#define FABLE_RETAIL_CGRAPHICDATABANK_PEEKGRAPHICINFOFRAME
#define FABLE_RETAIL_CRESOURCE_TOUCHRESOURCE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CGRAPHICFRAME
#define FABLE_RETAIL_CGRAPHICFRAME_GETTEXTURE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_ISNULL
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_COUNT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_C3DMESHMATERIAL_MAPBANKINDICES
#define FABLE_RETAIL_STATICBLOCKS_TEXTURE_HELPERS
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_GETAPPROPRIATEMIPMAP
#define FABLE_RETAIL_MESH_PRELOAD_CALLS_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEMANAGERMESHBASE_ACCEPTABLEPRELOADMIPMAP
#define FABLE_RETAIL_CGRAPHICINFOFRAME_CURRENTLOADEDMIPMAP
#include "engine/CEnginePrimitiveManagerMeshBase.h"
#include "engine/C3DMeshMaterial.h"
#include "engine/CGraphicInfo.h"
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CGraphicInfoFrame::GetTexture out of line as a pick-any COMDAT (retail 0x00B66C10 is
// that out-of-line copy). Internal to this TU; never called.
bool (CGraphicInfoFrame::* ReferenceGetTexture())(const CTexture**, unsigned long, unsigned long) const
{
    return &CGraphicInfoFrame::GetTexture;
}
}
