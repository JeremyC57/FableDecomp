// std::vector<CIntelligentPointer<CThing> >::vector(const vector& x) -- a copy
// Leaf: ??0?$vector@V?$CIntelligentPointer@VCThing@@@@V?$allocator@V?$CIntelligentPointer@VCThing@@@@@std@@@std@@QAE@ABV01@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0062ED40, 79 bytes.
// Callees: _Vector_base(n, a) 0x0062ED90, std::_Construct 0x004AA030.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_STLP_VECTOR_BASE_N_DECL_ONLY
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL
#define FABLE_RETAIL_STLP_CONSTRUCT_FASTCALL_DECL
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/fable_containers.h"

template std::vector<CIntelligentPointer<CThing> >::vector(const std::vector<CIntelligentPointer<CThing> >&);
