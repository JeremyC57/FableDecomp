// std::map<long, CEnginePrimitiveHandle>::operator[](const long&) -- STLport subscript: lower_bound, insert (k, CEnginePrimitiveHandle())
//   when absent, return the handle.
// Retail: Fable.exe (TLC, VC7.1) @ 0x005BBFD6, 170 bytes, __thiscall `ret 4`, a COMDAT of the CTCInventoryClothing object (/Gr /Os);
//   callers 0x005B9641 (0x005B9AAE, 0x005B9B6B; Ego_r: CTCInventoryClothing::MorphPrimitiveHandles is map<long, CEnginePrimitiveHandle>).
// Advisor kit r20 (2026-12-15): ported from a local three-parameter map model onto stlport/fable_map.h and engine/CEnginePrimitiveHandle.h,
//   so its spelling is the four-parameter STLport map that 0x005B9641 binds. Text: the Codex pass 33 respell unit
//   rows/005b9641/respell/005bbfd6, read as text. STLport spelling.
// Leaf: ??A?$map@JVCEnginePrimitiveHandle@@U?$less@J@std@@V?$allocator@U?$pair@$$CBJVCEnginePrimitiveHandle@@@std@@@3@@std@@QAEAAVCEnginePrimitiveHandle@@ABJ@Z
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_FORCEINLINE_RELEASE
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
// Flags: /Gr /Os
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_COPY_DECL
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#pragma optimize("t",on)
#include "engine/CEnginePrimitiveHandle.h"
#pragma optimize("s",on)
#include "stlport/fable_map.h"
namespace std {
template CEnginePrimitiveHandle& map<long,CEnginePrimitiveHandle>::operator[](const long&);
}
