// CObjectAugmentationSoundSet::CObjectAugmentationSoundSet() -- not yet played, empty sound name, no sound handle
// Leaf: ??0CObjectAugmentationSoundSet@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00765CC0, 32 bytes, thiscall, returns this; no caller and no stored address in Fable.exe.
// Name: both PDBs. FableWin.pdb has it on line 16 of tc_object_augmentations.hpp, in the class; the body is in engine/CObjectAugmentationSoundSet.h. VC7.1 writes it before
//   std::__default_constructed_aux 0x007688E0 and std::__default_constructed 0x00768FA0, which expand it.
// Callee: CCharString::CCharString(const char*, long) 0x0099EBF0 with the empty text 0x0122D70E.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_CTOR_INLINE
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_DTOR
#include <new>
#include "engine/CObjectAugmentationSoundSet.h"
namespace {
// Fidelity: scaffolding, not retail. Its use makes the compiler write the constructor; internal to this unit, never called.
void MakeSoundSet(void* place) { new (place) CObjectAugmentationSoundSet; }
void (*const MakeSoundSetUse)(void*) = &MakeSoundSet;
}
