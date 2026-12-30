// CThingSearchTools::GetPFirstLeafThing<CFilter_Bind2<CThingFilter_OverlappingSphere, CThingFilter_PosInContainmentVolume>, CThingBuilding>(const CFilter_Bind2<..>&, CThingBuilding**) const -- first scan-visible building whose physics bound overlaps the sphere and that contains the position
// Leaf: ??$GetPFirstLeafThing@V?$CFilter_Bind2@VCThingFilter_OverlappingSphere@@VCThingFilter_PosInContainmentVolume@@@@VCThingBuilding@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@VCThingFilter_OverlappingSphere@@VCThingFilter_PosInContainmentVolume@@@@PAPAVCThingBuilding@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006698D0, 206 bytes (`ret 8`).
// Callees: PeekTypeList 0x0049C780 (type list 3: buildings), CTCPhysicsBase::GetBoundingInfo 0x006AF640,
//   CThingFilter_PosInContainmentVolume::operator() 0x006A7B20. The sphere filter (own home 0x006689E0) is expanded in place.
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_FORCEINLINE
#define FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_GFSQR
#define FABLE_RETAIL_C3DVECTOR_NORMALISE_SQUARE_HELPER
#define FABLE_RETAIL_BOUND_SCAN_FILTER_INLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "engine/CThing.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThingBuilding.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_OverlappingSphere.h"
#include "engine/CThingFilter_PosInContainmentVolume.h"
typedef CFilter_Bind2<CThingFilter_OverlappingSphere, CThingFilter_PosInContainmentVolume> CBuildingFilter;
template bool CThingSearchTools::GetPFirstLeafThing<CBuildingFilter, CThingBuilding>(const CBuildingFilter&, CThingBuilding**) const;
