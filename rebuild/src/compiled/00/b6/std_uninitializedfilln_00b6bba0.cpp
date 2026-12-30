// std::uninitialized_fill_n(CLandscapeTheme*, unsigned int, const CLandscapeTheme&) -- placement-copy one 0x38-byte trivially copyable CLandscapeTheme into each of n slots and return the end
// Leaf: ??$uninitialized_fill_n@PAUCLandscapeTheme@@IU1@@std@@YIPAUCLandscapeTheme@@PAU1@IABU1@@Z
// Retail: Fable.exe @ 0x00B6BBA0, 43 bytes, `ret 4`: ecx = first, edx = n, the value on the stack; returns first + n in eax.
//   Called once, from the vector<record>::_M_fill_insert at 0x00B6C700 region (call site 0x00B6C7CC; catalog neighbours
//   Vector_InsertMultipleFill_Struct0x38 / Vector_Resize_Struct0x38).
// Callees: none (the element copy is an inline 14-dword rep movsd).
// Shape: STLport's `for (; n > 0; --n, ++first) _Construct(first, x)`: unsigned `test edx,edx ; jbe`, the null-checked placement
//   copy inside the loop, the cursor kept in eax. The element type is CLandscapeTheme of engine/CEngineLandscapeRenderer.h
//   (0x38 bytes); the catalog label's CAppearanceModifierGraphics::CEntry is propagated and is 0x28 bytes in the PDB.
#define FABLE_RETAIL_CENGINELANDSCAPERENDERER
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#include "stlport/fable_containers.h"
#include "engine/CEngineLandscapeRenderer.h"
template CLandscapeTheme* __fastcall std::uninitialized_fill_n<CLandscapeTheme*, unsigned int, CLandscapeTheme>(CLandscapeTheme*, unsigned int, const CLandscapeTheme&);
