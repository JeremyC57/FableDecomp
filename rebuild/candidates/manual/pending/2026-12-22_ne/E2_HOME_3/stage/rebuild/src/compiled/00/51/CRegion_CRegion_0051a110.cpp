// CRegion::~CRegion() -- destroy a world-map region record (two long vectors, names, def pointer, exit-text map)
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0051A110, length 158 bytes.
// Callees: _Rb_tree<CCharString, pair<const CCharString, C2DVector>, ...>::_M_erase(node*) @ 0x005149B0 (the
// recursive node eraser: right subtree first, then the node's CCharString key, then the node, then left),
// free @ 0x00BFEA14 (MSVCR71 free thunk, not operator delete), CCharString::~CCharString @ 0x0099EAE0, the def object's virtual slot 1.
// Label: the manifest's "~CAIStateGroup_SummonerCharge" is wrong (that state group is 0x24 bytes with an
// intelligent pointer at +0x14). The body is the destructor of CRegion: its 39 callers sit in CWorldMap
// (0x005066E0..) and the region vector code, and the member types match the CRegion PDB layout -- Maps and
// VisMaps vector<long>, Name / DisplayName / RegionDefName strings, PDef (CDefPointer<CRegionDef>),
// MiniMapGraphic string, MiniMapScale, MiniMapOffset, MiniMapRegionExitTextOffsets map.
//
// Shape: a NON-polymorphic class (no vtable store) whose members are destroyed in reverse order through
// their inline destructors: the STLport map (`clear()`: count test, _M_erase(root), leftmost/root/rightmost
// reset through the re-read header pointer, count = 0; then the header node freed with a null test), the
// strings out of line, the def pointer as a local copy (`dec [p+4] ; jne ; call [vt+4]`) with the member
// cleared inside the null test, and the two vectors' buffers freed with a null test (member +0 last, read
// into edi). The engine header CRegion.h carries the PDB layout with 16-byte vectors; retail vectors are 12
// bytes (everything after them sits 8 bytes lower, sizeof 0x58 = the `add edi,58h` stride of the CWorldMap
// region loop), so the class is modelled locally with retail offsets.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0051a110 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??1CRegion@@QAE@XZ
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CREGION
#define FABLE_RETAIL_CREGION_LOADBINARY
#define FABLE_RETAIL_CREGION_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY
#define FABLE_RETAIL_CDEFPOINTER_RELEASE_SELFDELETING_POINTEE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#include "engine/CRegion.h"

inline CRegion::~CRegion()
{
}

namespace {
// Inline-budget: scaffolding, not retail: makes this object emit the function above as the pick-any copy its callers have. Internal to this TU; never called.
#pragma inline_depth(0)
void ReferenceDestructor(CRegion& object) { object.CRegion::~CRegion(); }
#pragma inline_depth()
}
