// CIsFreeHopscotchBoard::operator()(CThing* thing) -- true for a thing whose virtual slot 48 flags carry bit 15 and whose +0x24 flags carry bit 13, when its user-action-point component (kind 0x2d, the component map at +0x44) reports the point free (0x007FEBF0)
// Leaf: ??RCIsFreeHopscotchBoard@@QBE_NABVCThingObject@@@Z
// Name fix (PB1, kit PB1_HDRHOME_2): self respelt from ??RCIsFreeHopscotchBoard@@QAE_NPAUCThing_Retail@@@Z to the Ego_r.pdb + FableWin.pdb
//   spelling ??RCIsFreeHopscotchBoard@@QBE_NABVCThingObject@@@Z that the landed caller(s) already bind (wrong binding: they bound a non-row
//   pick-any copy). The row emits the body from the copy owner 0x00941900's own declarations as the pick-any COMDAT through the address-of
//   helper (rule-3 inline + address-of home); comdat_cmp IDENTICAL to 0x00941900's copy, grade RELOCATION_MATCH.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00941BE0, length 96 bytes.
// Shape: `shr eax,0Fh ; test al,1`, `test ah,20h`, the key temporary in the dead argument slot, the lower-bound tail with the end entry read, `ret 4`.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY
#define FABLE_RETAIL_CTHINGOBJECT_HASPROPERTY_MASK_PASS26
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE_ACTIONPOINTFREE_PASS26
#define FABLE_RETAIL_HOPSCOTCH_FILTER_BODY
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_COPY_FORMAL
#define FABLE_RETAIL_C3DVECTOR_ORIGINAL_GROUPED_CROSS_PASS22
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CRIGHTHANDEDSET
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_CTHINGOBJECT_STATGETTYPE
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_HOPSCOTCH_FILTER_CALLED
#include "fable_assert.h"
#include "engine/C3DVector.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
#include "engine/CTCBase.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingObject.h"
#include "engine/CAIBrain.h"
#include "engine/CTCUserActionPointBase.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CThingSearchTools.h"
#include "engine/CIsFreeHopscotchBoard.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
#include "engine/CAIStateGroup_KidPlayHopscotch.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the shared header's inline CIsFreeHopscotchBoard::operator() so this object emits it out of
// line as a pick-any COMDAT (retail 0x00941BE0 is that out-of-line copy). Internal to this TU; never called.
bool (CIsFreeHopscotchBoard::* ReferenceOperator())(const CThingObject&) const
{
    return &CIsFreeHopscotchBoard::operator();
}
}