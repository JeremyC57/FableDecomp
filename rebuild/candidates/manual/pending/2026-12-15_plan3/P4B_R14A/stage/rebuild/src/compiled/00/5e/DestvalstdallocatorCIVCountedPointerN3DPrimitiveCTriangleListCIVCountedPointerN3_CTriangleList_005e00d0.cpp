// CIVCountedPointer::Reset(T*) -- adopt a raw pointer: release the current pointee (count down, self-delete at zero, empty), then store the new one with no AddRef
// Leaf: ?Reset@?$CIVCountedPointer@VCAnimComponentMap@@@@QAEXPAVCAnimComponentMap@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x005E00D0, 45 bytes, no retail caller: the unreferenced out-of-line COMDAT copy of the
// inline CIVCountedPointer<CAnimComponentMap>::Reset(CAnimComponentMap*) that the animation_set TU emits (retail links without /OPT:REF).
// Name (one PDB, owner rule 2026-11-30): FableWin.pdb's debug\animation_set.obj module stream lists ?Reset@?$CIVCountedPointer@VCAnimComponentMap@@@@QAEXPAVCAnimComponentMap@@@Z.
// Placement (best guess, rebuild/oracles/placement_guesses.tsv; coordinator ruling 2026-12-17 item 2): copy 1 of 2 in address
// order, T order taken from the module's listing order of this member. The copies are byte-identical with no relocations, so
// the bytes cannot place them.
// Was the shared stand-in ?Adopt@CIVCP@@QAEXPAUObj@@@Z (one name at many addresses).
// Emitted by explicit instantiation of the shared header's member (a select-any COMDAT, as retail's inline copy).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_CTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_STLP_DECAL_HEAP
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT
#define FABLE_RETAIL_CANIMATIONENTRY_GETCOMPONENT_BODY
#include "fable_string.h"
#include "engine/CIVCountedPointer.h"
#include "stlport/fable_containers.h"
#include "engine/CAnimationEntry.h"

template void CIVCountedPointer<CAnimComponentMap>::Reset(CAnimComponentMap*);
