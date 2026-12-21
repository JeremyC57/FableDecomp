// class CThing const ** __fastcall std::__find<class CThing const **, class CThing *>(class CThing const **, class CThing const **, class CThing *const &, struct std::random_access_iterator_tag const &)
// Leaf: ??$__find@PAPBVCThing@@PAV1@@std@@YIPAPBVCThing@@PAPBV1@0ABQAV1@ABUrandom_access_iterator_tag@0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0080D9E0; MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF22, LF22_TINST_A1; best evidence, one source): the retail caller 0x0080CD40 (CTCDExplosion::UpdateHitThings) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?Find_0080d9e0@@YIPAJPAJ0ABJUCIteratorTag@@@Z.
// Model: the caller 0x0080CD40's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_EXPLOSION_HITS_PASS29
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCBASE_COMPONENT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCEXPLODINGOBJECT_PASS22
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CVECTORMAP_INLINE_LOWERBOUND
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CARRAY_ORIGINAL_INDEX_BASE_PASS22
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_FILTER_BIND3_FUNCTION
#define FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_CTOR
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "engine/CThingCreatureBase.h"
#include "engine/C3DVector.h"
#include "engine/CIntelligentPointer.h"
#include "engine/C2DBoxI.h"
#include "engine/CTCDExplosion.h"
#include "engine/CTCExplodingObject.h"
#include "engine/CTCSmashableBase.h"
#include "engine/CMainGameComponent.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CFilter_Bind4.h"
#include "engine/CThingFilter_IsNot.h"
#include "engine/CThingFilter_IsNotList.h"
#include "engine/CThingFilter_IsWithinArea.h"
#include "engine/tcd_explosion_filters.h"
#include "stlport/fable_algorithm.h"
namespace NPhysicsHelpers{
C2DBoxI FABLE_FASTCALL GetLineThingSearchArea(const C3DVector&,const C3DVector&,float);
float FABLE_FASTCALL GetPerpendicularDistanceFromFiniteLine(const C3DVector&,const C3DVector&,const C3DVector&);
}
namespace std {
template<class I,class O,class F> inline O FABLE_FASTCALL transform(I first,I last,O dest,F fn){
    for(;first!=last;++first,++dest)*dest=fn(*first);
    return dest;
}
}
inline float CTCDExplosion::GetDistanceFromMeAsRatioOfDamageRadius(const CThing& t)const{
 return NPhysicsHelpers::GetPerpendicularDistanceFromFiniteLine(StartPos,EndPos,t.GetPos())/DamageRadius;
}
template CThing const ** __fastcall std::__find<CThing const **, CThing *>(CThing const **, CThing const **, CThing *const &, std::random_access_iterator_tag const &);
