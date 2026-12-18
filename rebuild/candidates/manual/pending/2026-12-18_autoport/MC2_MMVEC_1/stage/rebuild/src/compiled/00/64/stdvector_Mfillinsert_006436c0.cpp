// std::vector<CMinimapData::MinimapTheme>::_M_fill_insert 0x006436C0 (missing-code kit MC2_MMVEC_1; new manifest row)
// Leaf: ?_M_fill_insert@?$vector@W4MinimapTheme@CMinimapData@@V?$allocator@W4MinimapTheme@CMinimapData@@@std@@@std@@QAEXPAW4MinimapTheme@CMinimapData@@IABW434@@Z
// Flags: /O2 /Oy /W3 /Gr
// Retail: Fable.exe @ 0x006436C0, 272 bytes (+ int3 padding).
// Identity (element type proven): the landed resize 0x00643890 (call 0x006438D2) binds this spelling. The unit is vector<CMinimapData::MinimapTheme> (Ego_r.pdb
//   CMinimapData::MinimapThemeList, the class's only vector of that element; FableWin.pdb names its resize
//   ?resize@?$vector@W4MinimapTheme@CMinimapData@@...); retail has no ICF, so this address is that one instantiation.
// Shape: STLport 4.6 _M_fill_insert; the counted copy-backward loop is expanded inline (0x00643736..0x00643742, /Gr), and the free helpers are
//   the out-of-line __fastcall COMDATs retail calls: __uninitialized_copy 0x006433D0 (twice), fill 0x006431E0 (twice), uninitialized_fill_n
//   0x00643430; _M_insert_overflow 0x006435A0 is its own row (FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY).
// Model: the shared STLport 4.6 vector (stlport/fable_containers.h) with the opt-ins of the landed /Gr vector<NThingMap::CThingMapCell>
//   unit (0x0085E6C0 / 0x0085D6C0 / 0x0085DC30 / 0x0085DBD0 / 0x0085E2F0), over engine/CMinimapData.h's MinimapTheme (its PASS31
//   view and the prerequisite opt-ins of the landed 0x00642AA0 CMinimapData::PopulateMinimapThemeList). /Gr: every free helper of the
//   unit is __fastcall in retail (ecx / edx), and only under /Gr does VC7.1 expand __copy_backward_ptrs inside _M_fill_insert (253 v 272).
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_STLP_RANDOM_ACCESS_COPY_BACKWARD
#define FABLE_RETAIL_STLP_FILL_NOINLINE
#define FABLE_RETAIL_STLP_UNINITIALIZED_FILL_N_NOINLINE
#define FABLE_STLP_OUTOFLINE_UNINIT_COPY
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_C3DCOORDI_CTOR_WEATHER_PASS29
#define FABLE_RETAIL_C2DCOORDI_INITIALISE
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_C2DBOXI_CLIPTO_BODY
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_MINIMAP_COORD_COPY_PASS31
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_CDEFPOINTER_SETDYNAMICCAST_REREAD
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CMAINGAMECOMPONENT_SMART_POINTER_ACCESSORS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGBUILDING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_EDGES
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_CENTRE
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_STRONGESTTHEME
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CLIPTO
#define FABLE_RETAIL_CWORLDMAP_COORDCONVERT
#define FABLE_RETAIL_CENGINETHEMEDEF
#define FABLE_RETAIL_CMINIMAPDATA_PEEKDEFS
#define FABLE_RETAIL_CMAP
#define FABLE_RETAIL_CMAP_WORLDACCESSORS
#define FABLE_RETAIL_CWORLDMAP_CONVERTCOORDSTOLOCALBLOCK
#define FABLE_RETAIL_C2DBOXI_CTORS
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DBoxF.h"
#include "engine/CThing.h"
#include "engine/CThingBuilding.h"
#include "engine/CTCBase.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CMeshIntersectionData.h"
#include "engine/CDefClassBase.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CWorldMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CMap.h"
#include "engine/CEngineThemeDef.h"
#define FABLE_RETAIL_MINIMAP_AREA_FILTER_PASS31
#include "engine/CThingFilter_OverlappingArea.h"
#include "engine/CMinimapData.h"
#include "engine/C3DCoordI.h"

typedef CMinimapData::MinimapTheme MinimapTheme;
template void std::vector<MinimapTheme>::_M_fill_insert(MinimapTheme*, unsigned int, const MinimapTheme&);
