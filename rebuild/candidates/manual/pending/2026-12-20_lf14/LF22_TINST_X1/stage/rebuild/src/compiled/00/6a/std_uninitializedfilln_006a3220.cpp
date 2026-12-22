// struct std::pair<long, class CIntelligentPointer<class CThing>> * __fastcall std::__uninitialized_fill_n<struct std::pair<long, class CIntelligentPointer<class CThing>> *, unsigned int, struct std::pa
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@std@@IU12@@std@@YIPAU?$pair@JV?$CIntelligentPointer@VCThing@@@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006A3220; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF22_TINST_X1; best evidence, one source): the retail caller 0x006A3A70 (CThing>>>>::_M_insert_overflow) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ??$__uninitialized_fill_n@PAU?$pair@JU?$CIntelligentPointer@VCThing@FableFill_006a3220@@@FableFill_006a3220@@@....
// Model: the caller 0x006A3A70's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at bcbf7b4e7f).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY_ORIGINAL_CHAIN
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"

template std::pair<long, CIntelligentPointer<CThing> > * __fastcall std::__uninitialized_fill_n<std::pair<long, CIntelligentPointer<CThing> > *, unsigned int, std::pair<long, CIntelligentPointer<CThing> > >(std::pair<long, CIntelligentPointer<CThing> > *, unsigned int, std::pair<long, CIntelligentPointer<CThing> > const &, std::__false_type const &);
