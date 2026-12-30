// CThingFilter_IsValidCombatSpline and the search that uses it: operator() -- true when the thing is a camera point of the scripted-spline type whose spline is valid for the filter's animation and thing; GetAllThings<CThing, ..> -- appends every thing of the scans that the filter accepts
// Leaf: ??RCThingFilter_IsValidCombatSpline@?A0x6aa6404f@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085AFD0, 93 bytes (+ int3 padding), and 0x0085B0D0, 140 bytes.
// Callees: CVectorMap::LowerBound 0x004365B0 (PeekTC expanded, 0x3F), GetCameraPointType (virtual slot 28), CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing 0x0075D8B0; of the search PeekClassList 0x0049C770, the filter and
//   vector<CThing*>::_M_insert_overflow 0x00436AC0.
// Unit: the class stands in the unnamed namespace of one source file of Fable.exe, so the filter and the search stand in one file here; the row 0x0085B0D0 includes it.
// Classes: the shared headers; a class of an unnamed namespace has none. Members: Ego_r.pdb and FableWin.pdb.
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETSCRIPTNAME
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ALLTHINGSBODY_EGOD
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_GETCAMERAPOINTTYPE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST
#include "fable_compiler.h"
#include "engine/CBaseClass.h"
#include "engine/CCountedPointer.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CThingSearchTools.h"
#include "engine/CTCCameraPointScriptedSpline.h"

namespace {
class CThingFilter_IsValidCombatSpline {
public:
    CThingFilter_IsValidCombatSpline(long anim_index, CThing& thing) : AnimIndex(anim_index), Thing(&thing) { }
    bool operator()(const CThing& thing) const;               // 0x0085AFD0
private:
    long    AnimIndex;                                        // +0x00
    CThing* Thing;                                            // +0x04
};
}

bool CThingFilter_IsValidCombatSpline::operator()(const CThing& thing) const
{
    const CTCCameraPointScriptedSpline* spline;
    if (thing.PeekTC(TCI_CAMERA_POINT, &spline) && spline->GetCameraPointType() == CAMERA_POINT_TYPE_SCRIPTED_SPLINE)
        return spline->IsCombatSplineValidForAnimAndThing(AnimIndex, *Thing);
    return false;
}

template void CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>, CThingFilter_IsValidCombatSpline>(const CThingFilter_IsValidCombatSpline&, std::vector<CThing*>&) const;
