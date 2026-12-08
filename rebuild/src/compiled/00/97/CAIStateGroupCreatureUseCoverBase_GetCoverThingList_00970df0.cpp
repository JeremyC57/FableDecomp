// CAIStateGroup_CreatureUseCoverBase::GetCoverThingList(std::vector<CThing*>&) -- with a live target, collect the things within 15 units of the creature that can hide it from the target.
// Leaf: ?GetCoverThingList@CAIStateGroup_CreatureUseCoverBase@@MAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00970DF0, 307 bytes, virtual slot 23 (`ret 4`). Ego_r.pdb 0x00995BB0 / FableWin.pdb 0x02B85110.
// Shape (FableWin.pdb 0x02B85110, every callee resolved through its PDB name): IS_THING_ALIVE(PTargetThing) early return; a C2DVector
//   local from GetCreature().GetPos(); PeekThingSearchTools().GetAllThingsInRoughArea<CThing>(C2DBoxF(pos, 15.0f).ToC2DBoxI(),
//   GFFilter_Bind2(CThingFilter_CanBeUsedAsCover(), CThingFilter_MakesLineWithPosInDirectionOfLine(PTargetThing->GetPos(),
//   GetCreature().GetPos() - PTargetThing->GetPos())), things).
// Frame: the search instance 0x00971530 is compiled in this TU straight after its caller, so its template body is visible here
//   (engine/CThingSearchTools.h ORIGINAL_ROUGHAREA + ROUGHAREA_THISEND + ROUGHAREA_CELL_BYTEOFFSET + ROUGHAREA_TYPEDLOCAL, the set of
//   its landed twin 0x00746560): the CFilter_Bind2 temporary is then not exposed to an opaque callee and shares the dead away-vector
//   temporary's slot as retail does (sub esp,50h; a declaration only gives it a slot of its own, sub esp,58h, every later offset +8).
//   The emitted instance copy equals retail 0x00971530 (602 bytes, relocations masked); the ROUGHAREABODY and ROUGHAREA_EGOD texts
//   also match the leaf but give 752 / 757-byte copies (NEQ), so this set is the one retail compiled.
// Filters: CThingFilter_MakesLineWithPosInDirectionOfLine and CThingFilter_CanBeUsedAsCover have their FableWin constructors in this
//   file (0x02B85240 / 0x02B85220, right after GetCoverThingList); MakesLine has no shared header (as landed 0x006A7AD0, layout PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CTHING_IS_THING_ALIVE_PASS30
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_FROM3D
#define FABLE_RETAIL_C2DBOXF
#define FABLE_RETAIL_C2DBOXF_CENTRE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE
#define FABLE_RETAIL_CAISTATEGROUP_ENEMYCREATUREBASE_VSLOTS
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_COVERLIST
#define FABLE_RETAIL_CAISTATEGROUP_CREATUREUSECOVERBASE_TYPED_COVERLIST
#define FABLE_RETAIL_CAISTATEGROUP_TESTTESTTEST_PASS27
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_TYPEDLOCAL
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#include <math.h>
#include "rebuild_abi.h"
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/C3DVector.h"
#include "engine/C2DVector.h"
#include "engine/C2DBoxI.h"
#include "engine/C2DBoxF.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CWorld.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_CanBeUsedAsCover.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CAIStateGroup_CreatureUseCoverBase.h"

class CThingFilter_MakesLineWithPosInDirectionOfLine { public:   // no shared header; as landed 0x006A7AD0
    CThingFilter_MakesLineWithPosInDirectionOfLine(const C3DVector& pos, const C3DVector& line) : Pos(pos), Line(line) {}
    C3DVector Pos;                                  // +0x00
    C3DVector Line;                                 // +0x0c
    bool operator()(const CThing& thing) const;     // 0x006A7AD0
};

void CAIStateGroup_CreatureUseCoverBase::GetCoverThingList(std::vector<CThing*>& things)
{
    if (!IS_THING_ALIVE(PTargetThing))
        return;
    C2DVector pos(GetCreature().GetPos());
    PeekThingSearchTools().GetAllThingsInRoughArea<CThing>(C2DBoxF(pos, 15.0f).ToC2DBoxI(),
        GFFilter_Bind2(CThingFilter_CanBeUsedAsCover(),
            CThingFilter_MakesLineWithPosInDirectionOfLine(PTargetThing->GetPos(), GetCreature().GetPos() - PTargetThing->GetPos())),
        things);
}