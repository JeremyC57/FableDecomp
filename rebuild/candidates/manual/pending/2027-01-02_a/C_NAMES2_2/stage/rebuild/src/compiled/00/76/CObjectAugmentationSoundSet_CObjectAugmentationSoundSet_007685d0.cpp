// CObjectAugmentationSoundSet::CObjectAugmentationSoundSet(const CObjectAugmentationSoundSet&) -- the implicit copy constructor: played flag, sound name, sound handle
// Leaf: ??0CObjectAugmentationSoundSet@@QAE@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007685D0, 37 bytes, thiscall, returns this, `ret 4`; written by the compiler; no caller and no stored address in Fable.exe.
// Name: FableWin.pdb, tc_object_augmentations.obj. The landed map functions 0x00769980, 0x0076A110 and 0x0076AFF0 of this class have equal copies. Before, the name stood at
//   0x007688E0, which is std::__default_constructed_aux.
// Callee: CCharString::CCharString(const CCharString&) 0x0099EC30.
// Fidelity: scaffolding, not retail. Its use makes the compiler write the constructor; internal to this unit, never called.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_COPY
#define FABLE_RETAIL_COBJECTAUGMENTATIONSOUNDSET_IMPLICIT_DTOR
#include <new>
#include "engine/CObjectAugmentationSoundSet.h"
namespace {
void CopySoundSet(void* place, const CObjectAugmentationSoundSet& other) { new (place) CObjectAugmentationSoundSet(other); }
void (*const CopySoundSetUse)(void*, const CObjectAugmentationSoundSet&) = &CopySoundSet;
}
