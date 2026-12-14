// NCameraModes::CProjectileWeapon::GetHeightParamForPostionWithPhi(const C3DVector&, float) const -- the camera height parameter that puts a position on the view line at a given phi
// Leaf: ?GetHeightParamForPostionWithPhi@CProjectileWeapon@NCameraModes@@ABEMABVC3DVector@@M@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00879070, 1251 bytes; Ego_r.pdb / FableWin.pdb ?GetHeightParamForPostionWithPhi@CProjectileWeapon@NCameraModes@@ABEMABVC3DVector@@M@Z (private const).
// Coordinator fix (pass 33 rows kit g41, route R-LNK2005-HEADER, 2026-12-14): Codex pass 33 row 0x00879900 NCameraModes::CProjectileWeapon::Update
//   expands this body and emits its out-of-line copy as a pick-any COMDAT; this row defined it strongly, so the real VC7.1 link of the two
//   gave LNK2005. The body now lives in the shared engine/NCameraModes_CProjectileWeaponParams.h (0x00879900's text, moved there
//   verbatim), and this row emits the one pick-any COMDAT through an anonymous-namespace helper that names its own leaf (GOTCHAS nf86 /
//   nf88; EXTRA_RULES 2026-12-08 B12A 1). The member is private, so the address is named in an explicit instantiation ([temp.explicit]
//   turns off access checking there; pass 33 kit g20 form). The text above the include is 0x00879900's prelude (its configuration),
//   so this object's copy is that row's copy. Measured: the same section bytes as HEAD's strong copy (c32x/work/comdat.py).
//   Was: the same body as a strong out-of-line definition over a row-local copy of the helpers (79 lines).
#define FABLE_RETAIL_CAMERA_THING_GROW_PASS33
class CThing;
#include "fable_compiler.h"
#define FABLE_RETAIL_STLP_ORIGINAL_TRUE_UNINIT_COPY_PASS22
#define FABLE_RETAIL_STLP_VECTOR_CLEAR_DECL
#define FABLE_RETAIL_STLP_VECTOR_ALLOCATE_COPY_ORIGINAL_SCOPE_PASS22
#define FABLE_RETAIL_STLP_VECTOR_ULONG_ERASE_COPY_PASS27
#define FABLE_RETAIL_CAMERA_ROOT_ASSIGN_PASS33
#define FABLE_RETAIL_PALETTE_VECTOR_BASE_SIZE_PASS30
#define FABLE_RETAIL_QUICK_MENU_PAIR_ALLOCATE_PASS27
#define FABLE_RETAIL_C2DVECTOR_ORIGINAL_COPIES_PASS26
#define FABLE_RETAIL_C3DVECTOR_GETANGLEYZ
#define FABLE_RETAIL_C3DVECTOR_ADD_XY_GROUP
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COMPONENT_CTOR
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_SQUARE_GROUPS_PASS23
#define FABLE_RETAIL_IS_THING_ALIVE

#define FABLE_RETAIL_SUMMONER_ORB_LIMIT_UPPER
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS_FIRST
#define FABLE_RETAIL_C3DVECTOR_ISNONZERO_ORIGINAL_YXZ
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_C3DVECTOR_NONZERO
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C3DVECTOR_ACCURATE_MAGNITUDE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C3DVECTOR_CROSSWITHUP
#define FABLE_RETAIL_PROJECTILE_PRESSURE_PASS28
#define FABLE_RETAIL_PROJECTILE_SETFOV_PASS28
#define FABLE_RETAIL_NCAMERAMODES_CBASE_SETPOSITION_INLINE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER_INPUT
#define FABLE_RETAIL_CCAMERAMODEDEF_CYLINDER
#define FABLE_RETAIL_CPROJECTILEWEAPON_INVERTY_PASS28
#define FABLE_RETAIL_PROJECTILE_UPDATE_PASS28
#define FABLE_RETAIL_NCAMERAMODES_CPROJECTILEWEAPON_HEIGHT
#define FABLE_RETAIL_CUSERPROFILEMANAGER_ORIGINAL_TARGETING_QUERY
#define FABLE_RETAIL_CTCTARGETINGPLAYER_MAXDISTANCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_NCAMERAMODES_CBASE
#define FABLE_RETAIL_NCAMERAMODES_CBASE_CYLINDER
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_ACCESSORS
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_LEFTSTICK
#define FABLE_RETAIL_NCAMERAMODES_CBASE_INLINE_SETTERS
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#define FABLE_RETAIL_CUSERPROFILEMANAGER
#define FABLE_RETAIL_CUSERPROFILEMANAGER_VIDEODEFAULTS
#define FABLE_RETAIL_CUSERPROFILEMANAGER_CAMERAINPUT
#define FABLE_RETAIL_CTCHERORANGEDATTACKS_ZLOCKPRESSURE_INLINE
#define FABLE_RETAIL_CTCTARGETINGPLAYER_MAXTARGETINGDISTANCE
#define FABLE_RETAIL_CTCHERORANGEDATTACKS
#define FABLE_RETAIL_CTCTARGETINGPLAYER
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_STLP_VECTOR_C
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_C3DVECTOR_PACKED
#define FABLE_RETAIL_C3DVECTOR_SQUARED_MAGNITUDE_ORIGINAL_EXPR_PASS23
#define FABLE_RETAIL_C3DVECTOR_MAGNITUDE_SQRTF
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_C3DVECTOR_SQUARE_GROUPED_PASS23
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR_CROSS_OPERATOR_PASS29
#include <math.h>
#include <float.h>
#include "fable_assert.h"
#include "engine/GFLimit.h"
#include "engine/CAnimSet.h"
#include "rebuild_abi.h"
#include "engine/ThingAlive.h"
#include "engine/C2DExtentsI.h"
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingFilter_IsNot.h"

#include "engine/C2DBoxF.h"
class CThing;
#include "engine/NCameraModes_CProjectileWeapon.h"
#include "engine/CCameraModeDef.h"
#include "engine/NCameraModes_CTools.h"
#include "engine/CThingPhysical.h"
#include "engine/CThingGameObject.h"
#include "engine/CTCHitLocations.h"
#include "engine/CTCTargetingBase.h"
#include "engine/CTCTargetingPlayer.h"
#include "engine/CTCHeroRangedAttacks.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DCoordI.h"
#include "engine/CThingSearchTools.h"
#include "engine/CWorld.h"
#include "engine/CThingFilter_IsNot.h"
#include "fable_user_profile.h"

// The shared trigonometric functions use the same float-rounded turn constant as the root solver.
#include "engine/NCameraModes_CProjectileWeaponParams.h"

namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared inline body out of line as a pick-any COMDAT (retail
// 0x00879070 is that out-of-line copy). Internal to this TU; never called.
typedef float (NCameraModes::CProjectileWeapon::*OwnerFn)(const C3DVector&, float) const;
template<OwnerFn Fn> struct HeightParamOwner { static OwnerFn Reference() { return Fn; } };
template struct HeightParamOwner<&NCameraModes::CProjectileWeapon::GetHeightParamForPostionWithPhi>;
}
