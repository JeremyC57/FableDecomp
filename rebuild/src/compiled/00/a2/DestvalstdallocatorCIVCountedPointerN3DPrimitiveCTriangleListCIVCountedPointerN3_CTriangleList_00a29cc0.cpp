// CIVCountedPointer::~CIVCountedPointer() -- destroy the counted pointer: its inline Release() expanded (count down, pointee self-delete at zero, empty)
// Leaf: ??1?$CIVCountedPointer@VCAnimationData@C3DAnimationInfo@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A29CC0, 27 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CIVCountedPointer<C3DAnimationInfo::CAnimationData>::~CIVCountedPointer() that the lib_mesh_data_bank TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's .\Debug\lib_mesh_data_bank.obj module stream lists ??1?$CIVCountedPointer@VCAnimationData@C3DAnimationInfo@@@@QAE@XZ.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy 10 of 10 byte-identical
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

namespace C3DAnimationInfo { class CAnimationData; }

template CIVCountedPointer<C3DAnimationInfo::CAnimationData>::~CIVCountedPointer();
