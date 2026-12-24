// struct std::pair<unsigned long, class CAnimationEntry> * __fastcall std::__uninitialized_fill_n<struct std::pair<unsigned long, class CAnimationEntry> *, unsigned int, struct std::pair<unsigned long, 
// Leaf: ??$__uninitialized_fill_n@PAU?$pair@KVCAnimationEntry@@@std@@IU12@@std@@YIPAU?$pair@KVCAnimationEntry@@@0@PAU10@IABU10@ABU__false_type@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x005E1740; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x005E32F0 () binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?UninitFillN_AnimationEntryPair_005e1740@@YIPAUCAnimationEntryPair@@PAU1@IABU1@ABU__false_type@@@Z.
// Model: the caller 0x005E32F0's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at ed8d2e285b).
// Cleanup: carries the caller's row-local model (owner decision EXTRA_RULES b8b2bf130d: allowed, listed in LOCAL_MODEL_CLEANUP.tsv).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_DECL
#define FABLE_RETAIL_CANIMATIONENTRY_DTOR_SIZE_BODY     // ~CAnimationEntry as its home 0x00450BBA
#define FABLE_STLP_OUTOFLINE_UNINIT_FILL_N
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"
typedef std::pair<unsigned long, CAnimationEntry> SAnimationEntryPair;   // 0x14 bytes: CRC key + entry
template SAnimationEntryPair* __fastcall std::__uninitialized_fill_n<SAnimationEntryPair*, unsigned int, SAnimationEntryPair>(SAnimationEntryPair*, unsigned int, const SAnimationEntryPair&, const std::__false_type&);
