// NGraphicAppearance::CTCGraphicAppearance::~CTCGraphicAppearance() -- destroy the members in reverse order (the component list out of line, the primitive list cleared and its header freed, the tint-colour and mesh-effect maps emptied and their headers freed), then the CTCBase destructor as a tail jump
// Leaf: ??1CTCGraphicAppearance@NGraphicAppearance@@UAE@XZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004C5DA0, length 162 bytes. Called only by the deleting destructor 0x004C5D80
// (slot 0 of NGraphicAppearance::CTCGraphicAppearance's vtable 0x0123986C); the catalog label
// "CPatchTesselationEdgeStrip::~CPatchTesselationEdgeStrip" is propagated.
// Callees: the Components list destructor @ 0x004C3550 (out of line), the Primitives list clear @ 0x004C5690, the
//          _M_erase of the two maps' trees @ 0x004C2950 (TintColours) and @ 0x004C4490 (MeshEffects), free @ 0x00BFEA14 (x3, list and tree headers), ~CTCBase @ 0x00686830 (tail jump).
// Layout: as the landed CTCGraphicAppearance::UnregisterComponent 0x004C0000 (retail 0x5c bytes: 12-byte STLport maps
// at +0x0c / +0x18, one-word lists at +0x38 / +0x3c). The class stores no vtable in its destructor (`novtable`).
// Shape: the map destructors are inline here (out of line elsewhere): erase from the root when non-empty, reset the
// header's links through the re-read header pointer, zero the size, free the header; the zero lives in ebx.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE            // _List_base<CPrimitive>::clear 0x004C5690 stays a call
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_MERASE_DECL_ONLY           // _M_erase 0x004C2950, 0x004C4490
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_MOVEMENT
#define FABLE_RETAIL_CTCGRAPHICAPPEARANCE_EFFECT_ENTRY_PASS23
#define FABLE_RETAIL_ELECTROCUTED_LIFETIMES_PASS23        // declares the constructor and the destructor
#include "fable_string.h"
#include "stlport/fable_containers.h"
namespace NGraphicAppearance { class CAGraphicAppearanceComponent; class __declspec(novtable) CTCGraphicAppearance; }      // no vtable store in the destructor
template <> std::_List_base<NGraphicAppearance::CAGraphicAppearanceComponent*, std::allocator<NGraphicAppearance::CAGraphicAppearanceComponent*> >::~_List_base();   // 0x004C3550
#include "engine/NGraphicAppearance_CPrimitive.h"
#include "engine/NGraphicAppearance_CTCGraphicAppearance.h"

NGraphicAppearance::CTCGraphicAppearance::~CTCGraphicAppearance()
{
}
