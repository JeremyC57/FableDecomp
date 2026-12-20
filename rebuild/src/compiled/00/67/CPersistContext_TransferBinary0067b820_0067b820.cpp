// CPersistContext::Transfer<CReactionFrequencyTraitsArray>(CReactionFrequencyTraitsArray& value) -- the one-argument persist transfer as TLC's release persist macro calls it (CheckCRC(""), a CPersistTraits<CReactionFrequencyTraitsArray> local, MODE_LOAD_BINARY -> TransferBinaryIn, MODE_SAVE_BINARY -> TransferBinaryOut)
// Leaf: ??$Transfer@VCReactionFrequencyTraitsArray@@@CPersistContext@@QAEXAAVCReactionFrequencyTraitsArray@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067B820, length 140 bytes (144 with int3 padding), `ret 4`, /O2.
// Callees: CPersistContext::CheckCRC(const char*) @ 0x00404500 (the pooled empty key @ 0x0122D70E), CPersistTraits<CReactionFrequencyTraitsArray>::
//   TransferBinaryOut @ 0x00677840 / TransferBinaryIn @ 0x006778A0, ~CPersistTraits<CReactionFrequencyTraitsArray> @ 0x0067A520 (the traits local).
// Identity: Ego_r.pdb + FableWin.pdb name the named form ??$Transfer@VCReactionFrequencyTraitsArray@@@CPersistContext@@QAEXPBDAAVCReactionFrequencyTraitsArray@@@Z;
//   TLC's release persist macro drops the name argument (the one-argument convention of the landed Transfer<T> rows, e.g. 0x0046F8DA;
//   DEF15 ruling 3), and the caller 0x00679740 (COpinionReactionManagerDef::Transfer) binds this one-argument spelling since runs/orm.
// PRIORITY def17 (DEF16): was the descriptive member TransferBinary_0067b820 on a row-local CPersistContext / CPersistTraits / array model
//   (DEF15 NAME_FIXES 5); now the shared one-argument body (engine/CPersistContext.h FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY, as
//   CDegradableDef::Transfer 0x0067E290) over engine/CReactionFrequencyTraitsArray.h: the inline array ctor (the zero loop, `jb`) and the
//   out-of-line dtor, plus the new add-only opt-in FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_BINARY (the two binary members).
// LF17_RFTRAITS_1: the traits local's destructor is CPersistTraits<CReactionFrequencyTraitsArray>::~CPersistTraits 0x0067A520 (Ego_r proc 38,
//   opinion_reaction_manager_def.hpp line 81), which retail calls out of line on both exit paths; it was bound as ~CReactionFrequencyTraitsArray
//   (that body is 0x00677810). FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_DTOR_DECL_ONLY makes the family's in-class destructor a
//   declaration here (recorded divergence, the FABLE_RETAIL_STLP_MAP_DTOR_DECL_ONLY form): with the body visible VC7.1 inlines it (six header forms
//   measured, DIFFER 155v140 or a wrong binding; README), while retail's bytes call it.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CPERSISTCONTEXT
#define FABLE_RETAIL_CPERSISTCONTEXT_TRANSFER_BINARY_BODY
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CREACTIONFREQUENCYTRAITSARRAY_CTOR
#define FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_BINARY
#define FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_DTOR
#define FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_DTOR_DECL_ONLY
#include "engine/CDataOutputStream.h"
#include "engine/CPersistContext.h"
#include "engine/CReactionFrequencyTraitsArray.h"

template void CPersistContext::Transfer<CReactionFrequencyTraitsArray>(CReactionFrequencyTraitsArray& value);
