// CReactionFrequencyTraitsArray::~CReactionFrequencyTraitsArray() -- delete the low- and high-frequency traits object of each of the 79 reaction types
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00677810, length 40 bytes (+ int3 padding). Callees: operator delete @ 0x00BFE9BC (x2 per iteration).
// Leaf: ??1CReactionFrequencyTraitsArray@@QAE@XZ
// Identity (LF17_RFTRAITS_1): Ego_r.pdb opinion_reaction_manager_def.obj proc 2 (40 bytes, right after the ctor and before CPersistTraits<..>::
//   TransferBinaryOut / TransferBinaryIn / TransferIn, procs 3-5 = retail 0x00677840 / 0x006778A0 / 0x00677970); FableWin.pdb the same order. Its
//   C13 line records are opinion_reaction_manager_def.cpp lines 24-30: the destructor is defined out of line in the unit's .cpp, so its home is
//   strong, as here. Its byte-identical twin 0x0067A520 is CPersistTraits<CReactionFrequencyTraitsArray>::~CPersistTraits (whose only member,
//   DefaultVal, it expands), which landed under this spelling too (group-1 collision).
// Shape: one counted loop over the reaction types (`cmp esi,4Fh ; jb`, unsigned index), deleting row 0 then row 1 of the same column with bare
//   `operator delete` calls (CReactionFrequencyTraits has a trivial non-virtual destructor). Moved off the row-local model onto the shared header.
// Unit (Option S home of 0x0067A520): retail's opinion_reaction_manager_def.obj also emits the header-inline ~CPersistTraits<CReactionFrequency-
//   TraitsArray> (Ego_r proc 38, opinion_reaction_manager_def.hpp line 81, 40 bytes after the unit's five CReactionMatch_* deleting destructors,
//   as retail 0x0067A450..0x0067A4D0 -> 0x0067A520), expanding this destructor (defined above it in the same unit). The opt-in
//   FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_DTOR gives the specialization the family's in-class `~CPersistTraits() {}`; the
//   harness below (scaffolding, not a retail function; it references only that destructor) makes VC7.1 emit its pick-any COMDAT, which the
//   include row 0x0067A520 takes as its leaf. The harness symbol ?DestroyCPersistTraitsCReactionFrequencyTraitsArray@@YAXPAV?$CPersistTraits@
//   VCReactionFrequencyTraitsArray@@@@@Z is strong, unreferenced and has no retail address.
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_REACTIONFREQUENCYTRAITS_CLASS_CHAIN_PASS24
#define FABLE_RETAIL_CREACTIONFREQUENCYTRAITSARRAY_CTOR
#define FABLE_RETAIL_CPERSISTTRAITS
#define FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_DTOR
#include "engine/CDataOutputStream.h"
#include "engine/CReactionFrequencyTraitsArray.h"

CReactionFrequencyTraitsArray::~CReactionFrequencyTraitsArray()
{
    for (unsigned long i = 0; i < 79; ++i) {
        delete LowHigh[0][i];
        delete LowHigh[1][i];
    }
}

// Emission harness (scaffolding, not a retail function): a qualified call makes VC7.1 emit the inline traits destructor's COMDAT (0x0067A520),
// as retail's CPersistContext::Transfer<CReactionFrequencyTraitsArray> 0x0067B820 in the same unit does.
void DestroyCPersistTraitsCReactionFrequencyTraitsArray(CPersistTraits<CReactionFrequencyTraitsArray>* traits)
{
    traits->CPersistTraits<CReactionFrequencyTraitsArray>::~CPersistTraits();
}
