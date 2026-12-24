// CPersistContext::TransferVector<CHeroLogBook::CHeroLogBookEntry::ECategory>(const char* name, std::vector<ECategory>& value) -- persist one vector member: CRC-check the key, then by mode text load, text save, binary load, binary save, or reset to empty
// Leaf: ??$TransferVector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@CPersistContext@@QAEXPBDAAV?$vector@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@V?$allocator@W4ECategory@CHeroLogBookEntry@CHeroLogBook@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00619890, 180 bytes incl. the 5-entry jump table, `ret 8`.
// Name: Ego_r.pdb and FableWin.pdb; the caller 0x00606300 binds this spelling.
// Callees: CPersistContext::CheckCRC 0x00404500, std::vector<ECategory>::clear 0x00618170 (out of line), GFSerialiseVectorBinaryIn<ECategory> 0x00619620,
//   GFSerialiseVectorBinaryOut<ECategory> 0x00614750, CPersistContext::TransferVectorLoadText 0x009BB110 and TransferVectorSaveText 0x009BAC80 (both take
//   the CPersistContext_TransferableVector<ECategory> wrapper, vtable 0x012571A0).
// Shape: the mode switch is closed (`default: __assume(0)`: bare table jump, case bodies laid out 4,3,2,1,0); the 8-byte frame is the wrapper.
// Body: the shared text FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY of engine/CPersistContext.h, as in the landed 0x00569F20. The row's local
//   context, vector and enum are gone (2026-12-23).
#include "fable_compiler.h"
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_OUTOFLINE
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#include "engine/CHeroLogBook.h"

template void CPersistContext::TransferVector<CHeroLogBook::CHeroLogBookEntry::ECategory>(const char* name,
    std::vector<CHeroLogBook::CHeroLogBookEntry::ECategory, std::allocator<CHeroLogBook::CHeroLogBookEntry::ECategory> >& value);
