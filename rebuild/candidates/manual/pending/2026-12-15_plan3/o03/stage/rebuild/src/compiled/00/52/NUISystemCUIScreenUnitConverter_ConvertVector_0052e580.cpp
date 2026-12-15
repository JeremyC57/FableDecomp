// NUISystem::CUIScreenUnitConverter::ConvertVector(C2DVector v) -- convert a UI-space (640x480 design) vector to back-buffer pixels when relative coordinates are on: x / 640 * back-buffer width, y / 480 * back-buffer height; otherwise unchanged
// NF114 (2026-11-20, q11634..q11638): CUIScreenUnitConverter's five statics are private (`@@0`: Ego_d.pdb PUB32 + FableWin.pdb
//   LF_STMEMBER attrs = private; DefaultBackBufferWidth / Height are the original names of the 640 / 480 words 0x01375CD4 / 0x01375CD8).
// Leaf: ?ConvertVector@CUIScreenUnitConverter@NUISystem@@SI?AVC2DVector@@V3@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0052E580, 80 bytes, `ret 8` (static __fastcall: the hidden
//   C2DVector result in ecx, v by value on the stack).
// Callers: 20 call sites from 0x0052ED48 to 0x00620F0A, among them the landed NUISystem::CComponent::
//   GetTargetRelativeRenderPosition 0x0052EEC0 (call 0x0052EEF9) and UpdateZoom 0x0052F5C0 (call 0x0052F839).
// Label correction: catalogued as "ConvertX" (PDB ConvertX is float -> float, `SIMM`); this is Ego_r.pdb
//   `?ConvertVector@CUIScreenUnitConverter@NUISystem@@SI?AVC2DVector@@V3@@Z`, as the landed callers 0x0052EEC0 /
//   0x0052F5C0 already declare at this address.
// Data: CUIScreenUnitConverter::IsUsingRelativeCoords 0x013B8768, BackBufferWidth / BackBufferHeight 0x013B876C /
//   0x013B8770 (landed SetIsUsingRelativeCoords 0x004299A8), DefaultBackBufferWidth / DefaultBackBufferHeight 0x01375CD4 / 0x01375CD8 (.data
//   640.0f / 480.0f; landed UpdateZoom 0x0052F5C0).
// Shape: the result starts as a copy of v (x stays in st(0), y in the frame word) and is overwritten in the flag arm;
//   each axis is a divide statement then a `*=` statement: the one-expression `v.X / DefaultBackBufferWidth * BackBufferWidth` lets VC7.1
//   reassociate to `(BackBufferWidth / DefaultBackBufferWidth) * v.X` (globals first), and /Op adds 2 bytes. Twin of UnConvertVector 0x0052E530.
// Owner port (plan 3 kit o03, advisor r20 finding r20-2): this row defined ConvertVector strongly on a row-local CUIScreenUnitConverter
//   model, while landed 0x00531EC0, 0x005B9641, 0x0060EEB0, 0x0061E6D0 and 0x006224C0 emit the header inline (retail: an inline header
//   function whose out-of-line copy is this address) as a pick-any COMDAT: a link-level duplicate (LNK2005). It now takes the header's
//   inline body (engine/NUISystem_CUIScreenUnitConverter.h, the direct-global text 0x0060EEB0 / 0x005B9641 use; the ConvertX / ConvertY text
//   of the other three gives the same COMDAT but also emits ConvertX / ConvertY copies, which have their own rows), and a
//   scaffolding helper takes its address so this object emits the same pick-any COMDAT as those rows (the nf86 / nf88 form, as kit r16):
//   comdat_cmp IDENTICAL against all five. The bytes are the same.
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_VECTOR_INLINE
#define FABLE_RETAIL_CUISCREENUNITCONVERTER_ORIGINAL_DIMENSIONS
#include "engine/C2DVector.h"
#include "engine/NUISystem_CUIScreenUnitConverter.h"
namespace {   // Fidelity: scaffolding, not retail (emits the inline member's COMDAT; never called)
typedef C2DVector (__fastcall *ConvertVectorPtr)(C2DVector);
ConvertVectorPtr AddressOfConvertVector() { return &NUISystem::CUIScreenUnitConverter::ConvertVector; }
}
