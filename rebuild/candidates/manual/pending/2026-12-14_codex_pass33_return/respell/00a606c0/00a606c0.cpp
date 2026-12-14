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
