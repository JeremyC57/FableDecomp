// CThingSearchTools::GetPBestThing<CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InRegion >, CThingCompare_Nearest, CThing>(const CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InRegion >&, const CThingCompare_Nearest&, CThing**) -- nearest scan-visible thing passing both bound filters; result in *out, true when one was found
// Leaf: ??$GetPBestThing@V?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InRegion@@@@VCThingCompare_Nearest@@VCThing@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@VCThingFilter_HasTC@@VCThingFilter_InRegion@@@@ABVCThingCompare_Nearest@@PAPAVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004A9DA0, length 143 bytes (`ret 0Ch`).
// Callees: PeekClassList() 0x0049C770, CThingFilter_HasTC::operator() 0x006A80A0, CThingFilter_InRegion::operator() (Identity, naming wave 23: was CThingFilter_In2DRange; FableWin.pdb instantiates this template on CThingFilter_InRegion and the callee label names it) 0x006A7960, CThingCompare_Nearest::operator()<CThing> 0x004A8D80.
// Form: explicit instantiation of the shared body in engine/CThingSearchTools.h on the real element and filter types.
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_PEEKCLASSLIST
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTTHING_BODY_NULLTEST
#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasTC.h"
class CWorldMap;
class CThingFilter_InRegion : public std::unary_function<CThing, bool> {
public:
    CThingFilter_InRegion(const CWorldMap& world_map, long region) : WorldMap(world_map), Region(region) { }
    bool operator()(const CThing& thing) const;                          // 0x006A7960
private:
    const CWorldMap& WorldMap;
    long             Region;
};
typedef CFilter_Bind2<CThingFilter_HasTC, CThingFilter_InRegion> TFilter;
template bool CThingSearchTools::GetPBestThing<TFilter, CThingCompare_Nearest, CThing>(const TFilter&, const CThingCompare_Nearest&, CThing**) const;
