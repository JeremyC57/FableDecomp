// public: void __thiscall CThingSearchTools::GetAllThings<class CThingPhysical const, class std::vector<class CThingPhysical const *, class std::allocator<class CThingPhysical const *>>, class CFilter_B
// Leaf: ??$GetAllThings@$$CBVCThingPhysical@@V?$vector@PBVCThingPhysical@@V?$allocator@PBVCThingPhysical@@@std@@@std@@V?$CFilter_Bind2@VCThingFilter_BoundingBoxOverlapsMap@@VCThingFilter_HasNavigationInformation@@@@@CThingSearchTools@@QBEXABV?$CFilter_Bind2@VCThingFilter_BoundingBoxOverlapsMap@@VCThingFilter_HasNavigationInformation@@@@AAV?$vector@PBVCThingPhysical@@V?$allocator@PBVCThingPhysical@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008266E0; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Name (PDB, pdb): the retail caller 0x00821850 (CMap::InitCachedVolumes) binds this address under this spelling (census) and the
//   tracker's PDB name set spells it so.
//   Was the stand-in spelling ??$GetAllThings@VCThingPhysical@@U?$CResultVector@PAVCThingPhysical@@@@V?$CFilter_Bind2@VCThingFilter_Bounding....
// Model: the caller 0x00821850's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, LF22 kit tool; generated at 6a7ea7844d).
#define FABLE_RETAIL_MAP_CACHED_VOLUMES_PASS26
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CVECTORMAP_CTOR
#define FABLE_RETAIL_STLP_SORT_FASTCALL
#define FABLE_RETAIL_STLP_SORT_FASTCALL_BODY
#define FABLE_RETAIL_STLP_DESTROY_AUX_FASTCALL_DECL
#define FABLE_RETAIL_CVECTORMAP_SORT_INLINE
#define FABLE_RETAIL_CCONTAINMENTVOLUME
#define FABLE_RETAIL_CPHYSICSMESHOBJECT_NAVVOLUMES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_SCOPED_PTR_RESET
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_GETMAPBOX
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHINGPHYSICAL_STATTYPEFLAGS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCPHYSICSBASE
#include "fable_string.h"
#include "engine/CContainmentVolume.h"
#include "engine/CThingPhysical.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CPhysicsMeshObject.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_BoundingBoxOverlapsMap.h"
#include "engine/CThingFilter_HasNavigationInformation.h"
template<> FABLE_FORCEINLINE void std::vector<const CThingPhysical*>::push_back(const CThingPhysical* const& x)
{
    if (this->_M_finish != this->_M_end_of_storage._M_data) {
        std::_Construct(this->_M_finish, x);
        ++this->_M_finish;
    } else {
        _M_insert_overflow(this->_M_finish, x, _IsPODType(), 1, true);
    }
}
#include "engine/CThingSearchTools.h"
#include "engine/CMap.h"
template void CThingSearchTools::GetAllThings<CThingPhysical const, std::vector<CThingPhysical const *, std::allocator<CThingPhysical const *> >, CFilter_Bind2<CThingFilter_BoundingBoxOverlapsMap, CThingFilter_HasNavigationInformation> >(CFilter_Bind2<CThingFilter_BoundingBoxOverlapsMap, CThingFilter_HasNavigationInformation> const &, std::vector<CThingPhysical const *, std::allocator<CThingPhysical const *> > &) const;
