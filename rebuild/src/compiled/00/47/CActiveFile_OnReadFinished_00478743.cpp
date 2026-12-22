// Leaf: ??1?$_Vector_base@VCAbilityTrackLevelDef@@V?$allocator@VCAbilityTrackLevelDef@@@std@@@std@@QAE@XZ
// Name fix (PB1, kit PB1_TINST_2): self respelt from ?OnReadFinished@@YIXPAUS@@@Z to
//   ??1?$_Vector_base@VCAbilityTrackLevelDef@@V?$allocator@VCAbilityTrackLevelDef@@@std@@@std@@QAE@XZ, the STLport 4.6.2 member
//   spelling over the element type the caller fixes (no PDB set names it at this address; descriptive_names line), which the landed
//   caller(s) already bind (wrong binding). The body is the shared STLport header's, emitted by an explicit instantiation (grade
//   RELOCATION_MATCH at HEAD probe); the row-local model is retired.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_VIRTUALS
#include "engine/CAbilityTrackLevelDef.h"
#include "stlport/fable_containers.h"

// Explicit instantiation of the shared-header template: emits the pick-any COMDAT retail 0x00478743 is.
template std::_Vector_base<CAbilityTrackLevelDef, std::allocator<CAbilityTrackLevelDef> >::~_Vector_base();
