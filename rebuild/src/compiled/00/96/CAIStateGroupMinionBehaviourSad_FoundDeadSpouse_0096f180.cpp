// CAIStateGroup_MinionBehaviourSad::FoundDeadSpouse() -- search a 10x10 box around the creature for a dead spouse
// Leaf: ?FoundDeadSpouse@CAIStateGroup_MinionBehaviourSad@@AAE_NXZ
// Plan phase 4 (2026-11-05), C3DVector wave (rows with a second value class, from their landed source): the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: re-padded by-value maps +8.
// (first match of the relation filter); on a hit remember it in PSadBecauseOfThing.
// spouse is read through the reference AFTER the base ctor call (`lea ecx,[esp+0Ch] ; call ctor ; mov eax,[esp+14h] ; push eax`)
// instead of being hoisted into edi before it.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0096F180, length 185 bytes (+ int3 padding).
// Callees: the creature's position getter @ 0x004C73D0 (manifest "CVertexBufferWin32::DoSizeof" is propagated and wrong),
// __ftol2 @ 0x00BFEA70 (x and y truncated to int), CAIStateGroupBase::GetWorld @ 0x008FCFC0 (+0x20 = the world's
// CThingSearchTools), CThingSearchTools::GetPFirstThingInRoughArea<filter, CThingAICreature const> @ 0x0096F260
// (box, filter, out), the converting CIntelligentPointer temporary (vtable 0x01237F1C): ctor @ 0x00A01B10,
// SetPItem @ 0x00A01B90 (twice), GetPItem @ 0x00A01B50, dtor @ 0x00A01C10.
// Shape: C2DBoxI {x-5, y-5, x+5, y+5} in the frame, a one-word filter holding the creature, the out thing; the
// intelligent-pointer temporary reuses the filter's slot. PSadBecauseOfThing is +0x34.
// Classes: engine/CAIStateGroup_MinionBehaviourSad.h over engine/CAIStateGroupBase.h (account C, 2026-12-26); before, a local model.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_AWARENESS
#define FABLE_RETAIL_CAISTATEGROUPBEHAVIOURBASE_GETCREATUREMODEMANAGER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_CLIPAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ORIGINAL_ROUGHAREA
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_EGOD
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTROUGH
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_FIRSTROUGH_EGOD
#define FABLE_RETAIL_CTHINGMAP_PEEKCELL_INLINE
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_C2DBOXI_COPY
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_C2DBOXI_GETWIDTH
#define FABLE_RETAIL_C2DBOXI_GETHEIGHT
#define FABLE_RETAIL_CTHINGDEADCREATURE_STATTYPEFLAGS
#include "fable_compiler.h"
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/fable_ai_action_enums.h"
#include "engine/C3DVector.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CTCBase.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/C2DExtentsI.h"
#include "engine/CWorld.h"
class CTCMapwho;
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/C2DBoxI.h"
#include "engine/CThingDeadCreature.h"
#include "engine/CAIStateGroup_MinionBehaviourSad.h"

class CThingFilter_IsRelatedTo { public:
    CThingFilter_IsRelatedTo(const CThing& thing) : Thing(thing) { }     // ??0CThingFilter_IsRelatedTo@@QAE@ABVCThing@@@Z (both PDBs), expanded here
    bool operator()(const CThing& thing) const;                          // 0x006A8880
private:
    const CThing& Thing;
};

bool CAIStateGroup_MinionBehaviourSad::FoundDeadSpouse()
{
    const CThingDeadCreature* spouse;
    C2DBoxI area(GetCreature().GetPos().ToC2DCoordI(), 5);
    if (GetWorld().PeekThingSearchTools().GetPFirstThingInRoughArea(area, CThingFilter_IsRelatedTo(GetCreature()), &spouse)) {
        PSadBecauseOfThing = spouse;
        return true;
    }
    return false;
}
