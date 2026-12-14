// CEngineInternalPrimitive2DStaticMesh::GetObjectTransform() const -- an identity 2D transform (32 bytes) built by the out-of-line constructor @ 0x009E9AB0 in a local and copied into the hidden result
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A606C0, length 37 bytes.
// Callees: the transform's default constructor @ 0x009E9AB0 (on the 32-byte local; manifest "CDateAndTime::CDateAndTime" is propagated). Shape: VC7.1 has no
// named-return-value optimisation, so `CDateAndTime t; return t;` constructs the local and copies it with `rep movsd` (8 dwords) into the hidden pointer;
// `ret 4` pops that pointer, eax still holds it. The second copy of this body (0x00A606C0 / 0x00A60860) is the same method in another translation unit.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a606c0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$__default_constructed_aux@UCEntry@CChecksumCacheFile@@@std@@YI?AUCEntry@CChecksumCacheFile@@PAU12@ABU__false_type@0@@Z
// Flags: /O2 /Oy /W3 /Gr
// Inferred: STLport 4.6 map default construction. Both helpers are byte-identical.
// See PROOF.md for the inferred ordering, compiler control and enclosing map.
#define FABLE_RETAIL_PASS22_LIP_SYNC_SAMPLE_READ
#define FABLE_RETAIL_CHECKSUM_ENTRY_PASS33
#define FABLE_RETAIL_CBANKFILE_UPDATE_PASS27
#define FABLE_RETAIL_CDATEANDTIME_CTOR
#define FABLE_RETAIL_CWIDESTRING
#include "engine/CChecksumCacheFile.h"

// Fidelity: scaffolding, not retail. Expose the private mapped type for explicit instantiation.
struct CChecksumEntryAccess {
    typedef CChecksumCacheFile::CEntry Entry;
};
typedef CChecksumEntryAccess::Entry Entry;
FABLE_STATIC_ASSERT(sizeof(Entry) == 32);

template Entry std::__default_constructed_aux<Entry>(Entry*, const std::__false_type&);
