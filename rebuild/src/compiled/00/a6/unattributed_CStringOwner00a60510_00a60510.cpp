// CChecksumCacheFile::CEntry::CChecksumCacheFile::CEntry() -- constructs one CMember_009e9ab0 member at +0x0; the owning class is not identifiable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A60510, oracle length 12 bytes.
// Grade: landed -- byte-exact (RELOCATION_MATCH) and behaviour PASS under the Linux lane (Wine + DDK
//        13.10.4035 cl.exe); generated for a repeated body shape, see the batch README.
//
// Retail bytes:  push esi ; mov esi,ecx ; call CMember_009e9ab0::CMember_009e9ab0 ; mov eax,esi ; pop esi ; ret
// Default constructor of a non-polymorphic class whose only constructed member is a CMember_009e9ab0
// at +0x0 (default constructor @ 0x009E9AB0: stores a null data pointer and bumps the
// string-instance counter). No vtable store and no other initialisation, so the owning class
// cannot be named from the body; it is landed under a descriptive placeholder. One of
// 20 bodies of this shape.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00a60510 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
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
