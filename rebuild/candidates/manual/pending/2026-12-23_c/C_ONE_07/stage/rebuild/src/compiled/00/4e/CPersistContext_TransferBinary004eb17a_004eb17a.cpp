// Leaf: ??$TransferVector@VCExplosionRing@@@CPersistContext@@QAEXAAV?$vector@VCExplosionRing@@V?$allocator@VCExplosionRing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004EB17A.
// Form: as row 0x0046BE1F (the same template function, other types), shared headers.
#include "fable_compiler.h"
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CDataOutputStream.h"
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFERVECTOR_NAMED_BODY
#include "engine/CPersistContext.h"
#pragma optimize("s", on)
class CExplosionRing;


template void CPersistContext::TransferVector<CExplosionRing>(std::vector<CExplosionRing, std::allocator<CExplosionRing> >& vec);
