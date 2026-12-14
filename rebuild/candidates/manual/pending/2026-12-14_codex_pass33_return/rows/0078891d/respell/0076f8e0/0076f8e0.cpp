// Leaf: ??$__uninitialized_copy@PBU?$pair@VC3DVector@@V1@@std@@PAU12@@std@@YIPAU?$pair@VC3DVector@@V1@@0@PBU10@0PAU10@ABU__false_type@0@@Z
// Descriptive: one-source:caller. The frozen pair-vector copy constructor at 0076fb00 calls the typed 75-byte STLport copy.
// Flags: /Gr /O2 /Oy
#define FABLE_RETAIL_STLP_UNINIT_COPY_FALSE_FASTCALL_PASS26
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCWEAPONTRAIL_UPDATE
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCWeaponTrail.h"
typedef std::vector<std::pair<C3DVector,C3DVector> > PointPairs;
typedef std::pair<C3DVector,C3DVector> PointPair;
typedef std::vector<PointPairs> Trails;
template PointPair* FABLE_FASTCALL std::__uninitialized_copy(const PointPair*,const PointPair*,PointPair*,const std::__false_type&);
