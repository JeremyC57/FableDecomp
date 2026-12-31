// std::vector<CAppearanceModifierGraphics::CEntry>::_M_allocate_and_copy(unsigned int n, const CEntry* first, const CEntry* last) -- STLport: malloc n 24-byte graphic entries (none for zero), placement-copy [first, last) into them, return the new block
// Leaf: ??$_M_allocate_and_copy@PBUCEntry@CAppearanceModifierGraphics@@@?$vector@UCEntry@CAppearanceModifierGraphics@@V?$allocator@UCEntry@CAppearanceModifierGraphics@@@std@@@std@@IAEPAUCEntry@CAppearanceModifierGraphics@@IPBU23@0@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0045CD9B, length 71 bytes, `ret 0Ch` (thiscall: n, first, last).
// Callees: malloc @ 0x00BFEA0E.
// Label: the catalog "CActiveFile_AssignVector24" is behavioural. The single caller is the vector's operator= @ 0x0045CC79
// (landed as Vector<Record24>::Assign), which CAppearanceModifierDef::operator= (landed 0x0045CC04) applies to MorphGraphics,
// a CArray<CAppearanceModifierGraphics::CEntry>; the PDB CEntry is 24 bytes (Type, MorphType, BankIndex, RenderSizeX,
// StartMorphStrength, EndMorphStrength).
// Model: STLport 4.x _M_allocate_and_copy = allocate(n) + __uninitialized_copy(first, last, result, __false_type) with
// _Construct inlined (`new (p) T(value)`: the null test, then the implicit copy as a 6-dword `rep movsd` block).
// Shape: `push 6 ; pop ecx` and `pop ecx` after malloc = size TU (#pragma optimize("s", on)), no frame pointer.
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_UNINIT_COPY_FORCEINLINE
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_QUICK_MENU_PAIR_CONSTRUCT_PASS27
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#include "stlport/fable_containers.h"
#include "engine/CAppearanceModifierGraphics.h"
template CAppearanceModifierGraphics::CEntry* std::vector<CAppearanceModifierGraphics::CEntry >::_M_allocate_and_copy<const CAppearanceModifierGraphics::CEntry*>(unsigned int, const CAppearanceModifierGraphics::CEntry*, const CAppearanceModifierGraphics::CEntry*);
