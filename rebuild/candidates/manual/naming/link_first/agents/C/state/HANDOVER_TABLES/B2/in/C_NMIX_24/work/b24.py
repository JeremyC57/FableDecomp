from b3 import *
from pathlib import Path
import glob
t=open(glob.glob('SCRATCH/lanes/CD2/tree/rebuild/src/compiled/00/79/*_00799fb0.cpp')[0]).read().replace('\r\n','\n')
D=t[t.index('#define'):t.index('template void')].replace('#define FABLE_RETAIL_CTHINGFILTER_HASTC_OUTOFLINE\n','').replace('#define FABLE_RETAIL_CTHINGMARKER_STATTYPEFLAGS\n','').replace('#include "engine/CThingFilter_HasTC.h"\n','').replace('#include "engine/CThingMarker.h"\n','')
F='''namespace {
class CThingFilter_IsValidCombatSpline { public:              // both PDBs: a class of an unnamed namespace
    bool operator()(const CThing& thing) const;               // 0x0085AFD0
    long          AnimIndex;                                  // +0x00
    const CThing* Thing;                                      // +0x04
};
}
'''
wr('0085b0d0','''// CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>, CThingFilter_IsValidCombatSpline>(filter, result) const -- appends every thing of the scans that the filter accepts
// Leaf: ??$GetAllThings@VCThing@@V?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@VCThingFilter_IsValidCombatSpline@?A0x@@@CThingSearchTools@@QBEXABVCThingFilter_IsValidCombatSpline@?A0x@@AAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085B0D0, 140 bytes, `ret 8`. Caller: 0x00859EF0.
// Name: Ego_r.pdb and FableWin.pdb.
// Callees: PeekClassList 0x0049C770, the filter 0x0085AFD0, vector<CThing*>::_M_insert_overflow 0x00436AC0.
// Form: explicit instantiation of the shared header's body, as 0x00799FB0. The filter has no header.
'''+D+F+'''
template void CThingSearchTools::GetAllThings<CThing, std::vector<CThing*>, CThingFilter_IsValidCombatSpline>(const CThingFilter_IsValidCombatSpline&, std::vector<CThing*>&) const;''')
wr('0085afd0','''// CThingFilter_IsValidCombatSpline::operator()(const CThing& thing) const -- true when the thing is a camera point of the scripted-spline type whose spline is valid for the filter's animation and thing
// Leaf: ??RCThingFilter_IsValidCombatSpline@?A0x@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0085AFD0, 93 bytes (+ int3 padding).
// Callees: CVectorMap::LowerBound 0x004365B0 (PeekTC expanded, 0x3F), GetCameraPointType (virtual slot 28), CTCCameraPointScriptedSpline::IsCombatSplineValidForAnimAndThing 0x0075D8B0.
// Classes: the shared headers; the filter has none.
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_ISCOMBATSPLINE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_VTABLE
#define FABLE_RETAIL_CTCCAMERAPOINTDEFINITIONBASE_POINTTYPES
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_GETCAMERAPOINTTYPE
#define FABLE_RETAIL_CTCCAMERAPOINTSCRIPTEDSPLINE_VALIDANIMLIST
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/C3DVector.h"
#include "engine/CTCCameraPointScriptedSpline.h"
'''+F+'''
bool CThingFilter_IsValidCombatSpline::operator()(const CThing& thing) const
{
    const CTCCameraPointScriptedSpline* spline;
    if (thing.PeekTC(TCI_CAMERA_POINT, &spline) && spline->GetCameraPointType() == CAMERA_POINT_TYPE_SCRIPTED_SPLINE)
        return spline->IsCombatSplineValidForAnimAndThing(AnimIndex, *Thing);
    return false;
}''')
wr('007b9f60','''// CTCTavernBar::GetJug(long slot) -- the jug of the slot as an intelligent pointer, a null one past the end
// Leaf: ?GetJug@CTCTavernBar@@QAE?AV?$CIntelligentPointer@VCThingObject@@@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B9F60, 94 bytes (`ret 8`: the hidden result and the slot).
// Callees: CBaseIntelligentPointer's constructor 0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50. Class table 0x0125A858 (CIntelligentPointer<CThingObject>).
// Classes: the shared headers; CTCTavernBar is written here because engine/CTCTavernBar.h does not declare GetJug.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COPY
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "stlport/fable_containers.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
class CThingObject;
class CTCTavernBar : public CTCBase { public:
    std::vector<CIntelligentPointer<CThingObject> > Jugs;     // +0x0c
    CIntelligentPointer<CThingObject> GetJug(long slot);
};

CIntelligentPointer<CThingObject> CTCTavernBar::GetJug(long slot)
{
    if ((unsigned long)slot >= Jugs.size())
        return CIntelligentPointer<CThingObject>(0);
    return Jugs[slot];
}''')
