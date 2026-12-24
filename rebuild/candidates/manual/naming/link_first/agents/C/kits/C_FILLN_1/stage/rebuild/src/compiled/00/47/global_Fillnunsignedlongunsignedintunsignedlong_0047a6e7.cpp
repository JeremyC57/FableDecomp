// std::uninitialized_fill_n<CAbilityTrackDef*, unsigned int, CAbilityTrackDef >(first, n, x) -- copy-construct n elements from x, a null place skipped; returns first + n
// Leaf: ??$uninitialized_fill_n@PAVCAbilityTrackDef@@IV1@@std@@YIPAVCAbilityTrackDef@@PAV1@IABV1@@Z
// Flags: /Gr
// Retail: Fable.exe (TLC, VC7.1) @ 0x0047A6E7, 38 bytes, size-optimised /Gr TU (first in ecx, n in edx, `ret 4`).
// Identity: its only caller is std::vector<CAbilityTrackDef>::_M_fill_insert 0x0047A4A2, which names this instance.
// Body: the STLport 4.6 template of the shared stlport/fable_containers.h, explicitly instantiated (form of landed 0x00470BCD / 0x00476505).
// Copy constructor: ??0CAbilityTrackDef@@QAE@ABV0@@Z 0x004786CF, called out of line.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_UNINIT_FILL_N_FORCEINLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CABILITYTRACKDEF_MEMBERS
#define FABLE_RETAIL_CABILITYTRACKDEF_COPY_CTOR_DECL
#define FABLE_RETAIL_CABILITYTRACKLEVELDEF_MEMBERS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/CAbilityTrackDef.h"
template CAbilityTrackDef* std::uninitialized_fill_n<CAbilityTrackDef*,unsigned int,CAbilityTrackDef >(CAbilityTrackDef*, unsigned int, const CAbilityTrackDef&);
