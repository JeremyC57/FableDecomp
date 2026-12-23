// NEnvironmentInternal::CEnvironmentThemePriorityStackEntry::CEnvironmentThemePriorityStackEntry(const CEnvironmentThemePriorityStackEntry&) -- the implicit copy
//   constructor: copies the members in declaration order, the theme weights through CArray's copy constructor
// Leaf: ??0CEnvironmentThemePriorityStackEntry@NEnvironmentInternal@@QAE@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006B62B0, 67 bytes; no vtable store (the class has no virtual function).
// Callee: CArray<CThemeWeight>::CArray(const CArray&) 0x006B58F0.
// Name: Ego_r.pdb and FableWin.pdb. The caller is the vector insert 0x00889DA0 (48-byte elements); the only class of this shape there is this one: BaseWeight +0,
//   BaseWeightLocked +4, Themes +8, ThemeTransitionTargetID +0x14, ThemeTransitionInitialWeight +0x18, ThemeTransitionActive +0x1C, ThemeTransitionStartTime +0x20
//   (double), ThemeTransitionDuration +0x28.
// Implicit form: both PDBs flag this copy constructor as compiler-generated. Was a written constructor of a class made up in the row.
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_STLP_MAP
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CEnvironmentThemePriorityStackEntry.h"

namespace {
// Fidelity: scaffolding, not retail. It makes the compiler emit the implicit copy constructor as a COMDAT. Internal to this TU (hashed name), never called.
void EmitCopyConstructor(void* place, const NEnvironmentInternal::CEnvironmentThemePriorityStackEntry& other)
{
    new (place) NEnvironmentInternal::CEnvironmentThemePriorityStackEntry(other);
}
}
