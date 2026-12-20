// CPersistTraits<CReactionFrequencyTraitsArray>::~CPersistTraits() -- the traits object's destructor: its DefaultVal array's destructor expanded
//   (delete the low- and high-frequency traits object of each of the 79 reaction types)
// Leaf: ??1?$CPersistTraits@VCReactionFrequencyTraitsArray@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0067A520, 40 bytes; called out of line twice by CPersistContext::Transfer<CReactionFrequencyTraitsArray>
//   0x0067B820 (the traits local's destructor on both exit paths).
// Identity (LF17_RFTRAITS_1): Ego_r.pdb + FableWin.pdb name ??1?$CPersistTraits@VCReactionFrequencyTraitsArray@@@@QAE@XZ, user-declared (TPI onemethod
//   compgen=0 in both, as for all 200 CPersistTraits<T> types in Ego_r). Ego_r opinion_reaction_manager_def.obj proc 38 (40 bytes) follows the five
//   CReactionMatch_* scalar deleting destructors (procs 33-37, 31 bytes each), exactly as retail 0x0067A520 follows 0x0067A450..0x0067A4D0; its C13
//   line record is opinion_reaction_manager_def.hpp line 81 (a header body: pick-any, as here). Its only member is DefaultVal, so it expands the
//   array destructor and is byte-identical to 0x00677810 (~CReactionFrequencyTraitsArray, proc 2). Was ??1CReactionFrequencyTraitsArray@@QAE@XZ,
//   shared with 0x00677810 (group-1 collision).
// Option S include row (the 0x00C3CFA0 form): the body is the family's in-class empty destructor (engine/CReactionFrequencyTraitsArray.h,
//   FABLE_RETAIL_CPERSISTTRAITS_REACTIONFREQUENCYTRAITSARRAY_DTOR); the unit of 0x00677810, which defines the array destructor out of line as
//   retail's .cpp does, emits it as a pick-any COMDAT whose bytes equal retail's here; it is included below with no code of its own.
#include "../src/compiled/00/67/CReactionFrequencyTraitsArray_CReactionFrequencyTraitsArray_00677810.cpp"
