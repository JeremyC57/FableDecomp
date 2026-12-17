// CIVCountedPointer::Release() -- drop the counted reference (the pointee deletes itself on the last one) and empty the pointer
// Leaf: ?Release@?$CIVCountedPointer@VCAnimComponentBase@@@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x005DFAA0, 27 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CIVCountedPointer<CAnimComponentBase>::Release() that the animation_set TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\animation_set.obj module stream lists ?Release@?$CIVCountedPointer@VCAnimComponentBase@@@@QAEXXZ.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy 1 of 2 byte-identical
// 27-byte copies of the TU, as many as the module lists ?Release@ and ??1 names of CIVCountedPointer<T>. P4B_R13A's group-then-
// module-order reading: the Release group first, then the destructor group (each destructor sits just before its T's Reset copy,
// as the module lists ??1 just before Reset), T order from the module's listing order. Release and the destructor (Release
// inlined) compile to the same bytes, and the copies carry no relocations, so the bytes cannot place them.
// Was the shared stand-in ?Reset@AutoTinyCountedHandle@@QAEXXZ (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#pragma optimize("t", on)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"

class CAnimComponentBase;

template void CIVCountedPointer<CAnimComponentBase>::Release();
