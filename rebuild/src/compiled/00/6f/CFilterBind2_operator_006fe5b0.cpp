// CFilter_Bind2::operator()(thing) -- Require both the first predicate and sphere overlap.
// Leaf: ??$?RVCThingGameObject@@@?$CFilter_Bind2@VCThingFilter_MinAllowedRadius@@VCThingFilter_OverlappingSphere@@@@QBE_NABVCThingGameObject@@@Z
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12). Also: local GetLengthSquared respelled GetSquaredMagnitude (the header / FableWin.pdb method, same computation).
// Headers: the two filters, CFilter_Bind2, CThing and CTCPhysicsBase are the shared headers; the sphere test is expanded here in retail.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTHINGFILTER_OVERLAPPINGSPHERE_FORCEINLINE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CThing.h"
#include "engine/CThingFilter_MinAllowedRadius.h"
#include "engine/CThingFilter_OverlappingSphere.h"
#include "engine/CFilter_Bind2.h"
class CThingGameObject : public CThing {};
template bool CFilter_Bind2<CThingFilter_MinAllowedRadius,CThingFilter_OverlappingSphere>::operator()<CThingGameObject>(const CThingGameObject&)const;
