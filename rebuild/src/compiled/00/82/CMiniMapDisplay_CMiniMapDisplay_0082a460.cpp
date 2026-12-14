// CMiniMapDisplay::CMiniMapDisplay() -- mini-map display constructor: the CBase root, this vtable, one map primitive handle, empty marker handles / marker list / minimap list, a fade-in/fade-out flash fading to opaque black, the region minimap, no region
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0082A460, length 150 bytes.
// Label correction: catalogued as CHeroMorphDef::CHeroMorphDef, but the vtable stored is 0x01231768 =
// CMiniMapDisplay (rtti-vtables.tsv) and the members fit Ego_r.pdb CMiniMapDisplay with retail sizes.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0 (root vtable 0x0129A7C4), vector<CEnginePrimitiveHandle>::vector(size_type)
// @ 0x00485D30 (labelled "map::operator[]"), malloc @ 0x00BFEA0E (the list's 0x18-byte sentinel node),
// CRegionMinimap::CRegionMinimap @ 0x0066CCC0. Vtable 0x01231768.
// Layout (retail: 12-byte vectors, a one-word list, a 0x64-byte CRegionMinimap): MapPrimitiveHandles +0x04,
// MarkerPrimitiveHandles +0x10, MiniMapGraphic +0x1c, Markers +0x20, MarkerFlashFade +0x24 (CFadeInFadeOutBase:
// Active +0, FadeInTime +4, FadeOutTime +8, Closing +0xc, Opening +0xd, OpenTimer +0x10, CloseTimer +0x14,
// ToColour +0x18), the four prison/hill flags +0x40, MinimapList +0x44, RegionMinimapTexture +0x50,
// RegionMinimap +0x54, PRegion +0xb8, UpdateRequired +0xbc.
// Shape: the list sentinel is the inlined VC6 list constructor (head zeroed, malloc, self-linked); the fade's
// colour is a CRGBColour(R, G, B, A) frame temporary (stored R, G, B, then A) copied as one word.
// HP29 (2026-11-30, R522-5): CRGBColour / CFadeInFadeOutBase from the shared headers (was a row-local model with an inline ctor that
//   defined ??0CFadeInFadeOutBase@@QAE@XZ beside retail's row 0x00436560): engine/CFadeInFadeOutBase.h, opt-ins _OPEN (typed ToColour,
//   engine/CRGBColour.h) and _HP29_INLINE_CTOR (the 0x00436560 body, inline). Same layout (sizeof 0x1c, ToColour +0x18).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/0082a460 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ??0CMiniMapDisplay@@QAE@XZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CSURFACE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CTOR_OUTOFLINE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CMINIMAPDISPLAY
#define FABLE_RETAIL_CMINIMAPDISPLAY_ADDMARKER
#define FABLE_RETAIL_CMINIMAPDISPLAY_HP26_DECLS
#define FABLE_RETAIL_CMINIMAPDISPLAY_DRAWMARKERS
#define FABLE_RETAIL_CMINIMAPDISPLAY_GETDRAWPOSITION
#define FABLE_RETAIL_CREGIONMINIMAP
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CFADEINFADEOUTBASE_OPEN
#define FABLE_RETAIL_CFADEINFADEOUTBASE_HP29_INLINE_CTOR
#define FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR_DTOR_OUTOFLINE
#define FABLE_RETAIL_MINIMAP_DISPLAY_LIFETIME_PASS33
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_DTOR
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30
#define FABLE_RETAIL_PROJECTILE_COUNTED_RELEASE_PASS30
#define FABLE_RETAIL_CIVCOUNTEDPOINTEEBASE_RELEASE_ORIGINAL_SCOPES_PASS22
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_ADOPT
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RESET_FORCEINLINE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER_RELEASE_FORCEINLINE
#define FABLE_RETAIL_MORPHING_SPRITE_DRAW_PASS29
#define FABLE_RETAIL_PROJECTILE_HANDLE_SPEED_PASS30
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE_CLEAR_FORCEINLINE
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#include "fable_compiler.h"
#include "engine/CThing.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/CRGBColour.h"
#include "engine/CMinimapData.h"
#include "engine/CMiniMapDisplay.h"

CMiniMapDisplay::CMiniMapDisplay()
    : MapPrimitiveHandles(1), MiniMapGraphic(0), MiniMapIsPrisonCourtyard1(false),
      MiniMapIsPrisonCourtyard2(false), MiniMapIsHeadsmansHillNorth(false),
      MiniMapIsHeadsmansHillSouth(false), RegionMinimapTexture(0), PRegion(0),
      UpdateRequired(false)
{
}
