// Leaf: ??0CEntry@CChecksumCacheFile@@QAE@XZ
// Flags: /O2 /Oy /W3 /Gr
// FableWin 1133 shows the implicit inline entry constructor. Instantiate its shared factory.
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
