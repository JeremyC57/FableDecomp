// Leaf: ?UpdateAdditionalImpulse@CTCDPhysicalObstruction@@AAEXXZ
// Link-first (strong-copy rows, 2026-12-22): 0x007FDA80 is the template std::_For_each (Ego_r.pdb, FableWin.pdb), where the row defined a strong
//   ForEach. CThing, CThingCreatureBase and CIntelligentPointer come from the shared headers.
// CTCDPhysicalObstruction::UpdateAdditionalImpulse() -- collect the creatures in the obstruction line's search area that are not on the ignore list, within the line's radius and affected by obstructions, and push each one off the smeared-out line
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FD580, 194 bytes (plain `ret`, 0x44-byte frame).
// Callees: GetLineThingSearchArea(const C3DVector&, const C3DVector&, float) @ 0x008F58C0 (`__fastcall`, C2DBoxI by hidden pointer),
// CTCBase::GetThingSearchTools() @ 0x00686D80, CThingSearchTools::GetAllThingsInRoughArea<CThingCreatureBase,
// vector<CThingCreatureBase*>, CFilter_Bind3<CThingFilter_IsNotList, CThingFilter_IsWithinArea, CThingFilter_IsAffectedByObstructions>>
// @ 0x007FDB10 (manifest label carries another instantiation), std::for_each<CThingCreatureBase**, CKeepOutOffSmearedOutLine>
// @ 0x007FDA80 (`__fastcall`, the functor returned by hidden pointer; manifest "_For_each<..., CApplyAdditionalImpulseIf...>" is
// a propagated name), free @ 0x00BFEA14 (the vector storage).
// Layout: Ego_r.pdb CTCDPhysicalObstruction: StartPos +0x0c, EndPos +0x18, Radius +0x28, ThingsToIgnoreObstruction +0x2c; the
// filter types and sizes are Ego_r.pdb (CThingFilter_IsNotList {PNotList, PNotList2}, CThingFilter_IsWithinArea {StartPos*,
// EndPos*, Radius, IncludeThingRad}, the one-byte anonymous-namespace CThingFilter_IsAffectedByObstructions, CFilter_Bind3 =
// three filter pointers; CKeepOutOffSmearedOutLine {StartPos*, EndPos*, Radius}).
// Shape: the creature vector and the area filter are named locals built before the area call; the list filter, the
// obstruction filter and the binder are temporaries of the search call (their frame words are reused by the for_each functor
// and its returned copy); the functor has the implicit copy (integer moves); the vector storage is freed with the shared zero
// register. Retail keeps the vector's first pointer in esi across for_each, which needs VC7.1 to know that neither the search
// nor for_each lets the vector's address escape: both instantiations live in this TU (0x007FDB10 / 0x007FDA80) and were known
// to the original compile. The search is the shared engine/CThingSearchTools.h template with the define set of the other vector instances
// (0x007F4500, 0x007F4020); its copy here has the 688 bytes of 0x007FDB10 except
// the order of base and index in one address (0x007FDC24: `[eax+ebx]` there, `[ebx+eax]` here). The filter classes, the tool class and the box come from the shared headers.
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
// Inline-budget: FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE (shared header, noinline) -- the search 0x007FDB10 calls the growth 0x006F2680; without it
//   the copy has 822 v 688 bytes.
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_THINGFILTER_ISNOTLIST_INLINE_POINTER_LIST_CTOR
#define FABLE_RETAIL_EXPLOSION_HITS_PASS29                  // engine/CThingFilter_IsWithinArea.h
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_FRAMEUPDATE    // UpdateAdditionalImpulse and the line handles
#define FABLE_RETAIL_CTCDPHYSICALOBSTRUCTION_IGNORE_VECTOR
#include <stddef.h>
#include "engine/C3DVector.h"
#include "engine/CThing.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CFilter_Bind3.h"
#include "engine/CThingFilter_IsNotList.h"
#include "engine/CThingFilter_IsWithinArea.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/NCreatureMode.h"
#include "engine/CTCDPhysicalObstruction.h"
namespace NPhysicsHelpers { C2DBoxI __fastcall GetLineThingSearchArea(const C3DVector& start, const C3DVector& end, float radius); }   // 0x008F58C0
namespace {
class CThingFilter_IsAffectedByObstructions {               // operator() 0x007FDA20; expanded in the search 0x007FDB10
public:
    bool operator()(const CThing& thing) const
    {
        const CTCCreatureModeManager* mode_manager;
        if (thing.PeekTC(&mode_manager) && mode_manager->GetCurrentMode().GetType() == NCreatureMode::MODE_HIT_BY_EPIC_SPELL)
            return false;
        return true;
    }
};
}
class CKeepOutOffSmearedOutLine { public:
    const C3DVector* StartPos;
    const C3DVector* EndPos;
    float            Radius;
    CKeepOutOffSmearedOutLine(const C3DVector& start, const C3DVector& end, float radius) : StartPos(&start), EndPos(&end), Radius(radius) { }
    void operator()(CThing* thing) const;              // 0x007FD8D0
};
// std::_For_each as both PDBs spell it (Ego_r.pdb 0x007F8F00): a template that is not declared inline, so the TU calls its own pick-any copy.
namespace std {
template <class _InIt, class _Fn1> _Fn1 __fastcall _For_each(_InIt first, _InIt last, _Fn1 func)   // 0x007FDA80
{
    for (; first != last; ++first)
        func(*first);
    return func;
}
}

void CTCDPhysicalObstruction::UpdateAdditionalImpulse()
{
    std::vector<CThingCreatureBase*> creatures;
    CThingFilter_IsWithinArea withinArea(StartPos, EndPos, Radius, false);
    C2DBoxI area = NPhysicsHelpers::GetLineThingSearchArea(StartPos, EndPos, Radius);
    GetThingSearchTools().GetAllThingsInRoughArea<CThingCreatureBase>(area,
        CFilter_Bind3<CThingFilter_IsNotList, CThingFilter_IsWithinArea, CThingFilter_IsAffectedByObstructions>(
            CThingFilter_IsNotList(ThingsToIgnoreObstruction), withinArea, CThingFilter_IsAffectedByObstructions()), creatures);
    std::_For_each(creatures.begin(), creatures.end(), CKeepOutOffSmearedOutLine(StartPos, EndPos, Radius));
}
