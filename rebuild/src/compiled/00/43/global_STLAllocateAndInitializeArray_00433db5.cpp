//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00433db5 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??$_M_allocate_and_copy@PBVCWideString@@@?$vector@VCWideString@@V?$allocator@VCWideString@@@std@@@std@@IAEPAVCWideString@@IPBV2@0@Z
// Flags: /O2 /Oy /W3 /Gr /Os
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#include "fable_string.h"
#include "stlport/fable_containers.h"
template CWideString* std::vector<CWideString>::_M_allocate_and_copy<const CWideString*>(unsigned int, const CWideString*, const CWideString*);
