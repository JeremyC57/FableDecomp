// std::_Construct(CProfileManager::CProfileTreeEntry*, const CProfileManager::CProfileTreeEntry&) -- placement copy of a profile-tree node: the 0x48-byte CProfile (out-of-line copy), id, children vector and parent pointer
// Leaf: ??$_Construct@UCProfileTreeEntry@CProfileManager@@U12@@std@@YIXPAUCProfileTreeEntry@CProfileManager@@ABU12@@Z
// Retail: Fable.exe @ 0x009F9A90, 43 bytes; __fastcall-shaped STLport helper (ecx = element slot, edx = source element).
// Callees: CProfile copy ctor @ 0x009F9450, vector copy ctor @ 0x009F9930.
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CPROFILEMANAGER_PROFILETREE_ONE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_CTOR_OUTOFLINE
#include "engine/CProfileManager.h"
template void __fastcall std::_Construct(CProfileManager::CProfileTreeEntry*, const CProfileManager::CProfileTreeEntry&);
