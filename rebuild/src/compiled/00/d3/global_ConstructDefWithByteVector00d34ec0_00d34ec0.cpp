// std::_Construct(CFireHeartPatternDef*, const CFireHeartPatternDef&) -- STLport 4.6, explicit instantiation of the shared template
// Leaf: ??$_Construct@VCFireHeartPatternDef@@V1@@std@@YIXPAVCFireHeartPatternDef@@ABV1@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00D34EC0, length 37 bytes (+ int3 padding).
// Callees: CDefClassBase::CDefClassBase(const CDefClassBase&) @ 0x0046644C, vector<bool> copy constructor @ 0x00D34F00.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_VECTOR_COPY_DECL_ONLY
#define FABLE_RETAIL_CFIREHEARTPATTERNDEF_IMPLICIT_COPY
#include "stlport/fable_containers.h"
#include "engine/CFireHeartPatternDef.h"
template void __fastcall std::_Construct(CFireHeartPatternDef*, const CFireHeartPatternDef&);
