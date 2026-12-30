// std::__copy(CIntelligentPointer<CThing>* first, last, result, random access) -- copies the pointers one by one
// Flags: /Gr
// Leaf: ??$__copy@PAV?$CIntelligentPointer@VCThing@@@@PAV1@H@std@@YIPAV?$CIntelligentPointer@VCThing@@@@PAV1@00ABUrandom_access_iterator_tag@0@PAH@Z
// Name: no PDB lists this instance; the STLport 4.6 name on the proven types.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004AA610, 60 bytes.
// Body: the shared template of stlport/fable_containers.h, instantiated on the proven types.
// Callees: CBaseIntelligentPointer::GetPItem 0x00A01B50, SetPItem 0x00A01B90.
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
class CThing;
template CIntelligentPointer<CThing>* __fastcall std::__copy(CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, CIntelligentPointer<CThing>*, const std::random_access_iterator_tag&, int*);
