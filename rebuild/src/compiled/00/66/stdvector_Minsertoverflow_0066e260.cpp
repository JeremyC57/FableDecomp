// std::vector::_M_insert_overflow(pointer position, const value_type& x, const __false_type&, size_type fill_len, bool atend) -- (vector<CUnprovenElement_0066e260>) STLport growth insert for an 8-byte element STLport does not know to be POD: allocate size + max(size, fill_len) elements, copy-construct the head, x (once, or fill_len times) and the tail unless atend, free the old block, adopt the new one
// Leaf: ?_M_insert_overflow@?$vector@URegionMinimapCellData@CRegionMinimap@@V?$allocator@URegionMinimapCellData@CRegionMinimap@@@std@@@std@@IAEXPAURegionMinimapCellData@CRegionMinimap@@ABU34@ABU__false_type@2@I_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0066E260, 259 bytes (+ int3 padding), thiscall, `ret 14h` (five arguments).
// Identity: element `CUnprovenElement_0066e260` -- DESCRIPTIVE element type: `CUnprovenElement_0066e260` is a placeholder for an unidentified 8-byte element; evidence: its callers are an unlabelled resize helper 0x0066E480 and C3DVector push_back labels (propagated); the element is not named.
//   Family F008 (25 byte-identical bodies, each its own COMDAT next to the TU that first instantiated it): the manifest
//   label "std::vector_Realloc_And_Copy" is propagated and behavioural. STLport 4.6 vector.c `_M_insert_overflow(pos, x,
//   const __false_type&, fill_len, atend)` (no EH: _STLP_TRY/_STLP_UNWIND are empty) with every callee inlined.
// Form: as row 0x008D61A0 (the same template function), the types as in row 0x0066DEB0, shared headers.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DCOORDI_INITIALISE
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CSURFACE_SETPIXEL_COLOUR
#define FABLE_RETAIL_CSURFACE_SAVEASTGA
#define FABLE_RETAIL_CRGBCOLOUR
#define FABLE_RETAIL_CRGBCOLOUR_SETCHANNEL
#define FABLE_RETAIL_CRGBCOLOUR_INTERPOLATE
#define FABLE_RETAIL_STLP_VECTOR_SWAP
#define FABLE_RETAIL_CREGIONMINIMAP
#define FABLE_RETAIL_CREGIONMINIMAP_POPULATE
#define FABLE_RETAIL_CREGIONMINIMAP_BUILDTGA
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/CMainGameComponent.h"
#include "engine/CRegionMinimap.h"

template void std::vector<CRegionMinimap::RegionMinimapCellData, std::allocator<CRegionMinimap::RegionMinimapCellData> >::_M_insert_overflow(CRegionMinimap::RegionMinimapCellData *, CRegionMinimap::RegionMinimapCellData const &, std::__false_type const &, unsigned int, bool);
