// CAIStateGroup_MinionReactToUnconsciousPerson::FindUndiscoveredUnconsciousPerson() -- once a second (staggered by the
// Leaf: ?FindUndiscoveredUnconsciousPerson@CAIStateGroup_MinionReactToUnconsciousPerson@@ABEPAVCThingCreatureBase@@XZ
// Naming wave 18: the global stand-in g_framesPerSecond (0x01375550) is the protected static long CMainGameComponent::ConstantFPS, read through the
//   inline static accessor GetConstantFPS() as retail code outside the class does (name-only: the bytes are unchanged).
// creature's UID), find the nearest not-yet-discovered unconscious ally the creature is aware of within a 7-unit box.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00937B10, length 261 bytes (+ int3 padding).
// Callees: GFGetCurrentFrame @ 0x0049D870, __allrem @ 0x00BFEC30 (signed 64-bit `(frame + UID) % fps`), CThing::
// GetPosition @ 0x004C73D0 (x2), __ftol2 @ 0x00BFEA70 (x2), CAIStateGroupBase::PeekThingSearchTools @ 0x008FD000,
// CThingSearchTools::GetPBestThingInRoughArea<CFilter_Bind4<CThingFilter_IsAICreatureAwareOf, CThingFilter_IsUnconscious,
// CThingFilter_IsAnAlly, std::unary_negate<CThingFilter_HasBeenDiscovered>>, CThingCompare_Nearest, CThingCreatureBase>
// @ 0x00937420. Global: the frame-rate long
// @ 0x01375550 (read first).
// B3 link-first (account B, B_UNCONSCIOUS_1): ported off its local model (CAIStateGroupBase / CThingSearchTools / filter / C2DBoxI stand-ins
//   and an `auto_inline(off)` input-reading stand-in GetPBestThingInRoughArea defined STRONGLY under a non-template spelling, so the template self
//   0x00937420 lost its binding) onto the shared headers, on the define / include set of the landed template row 0x00937420 (same retail TU: Ego_r.pdb
//   0x0095A6E0 / 0x0095A940 / 0x0095AB80 / 0x0095AC90 one compiland) + CAIStateGroupBase GETCREATURE / PEEK, CMainGameComponent, CWorld. The call
//   spells the PDB factory GFFilter_Bind4 (FableWin 0x02B70F30) with std::not1 (FableWin 0x02B70F00) and the CThingFilter_IsAnAlly ctor
//   (FableWin 0x02B70DB0 ??0CThingFilter_IsAnAlly@@QAE@ABVCThing@@@Z); it now binds the template instance itself (pick-any copy comdat_cmp
//   IDENTICAL to 0x00937420's). The frame stagger reads (GetFrame() + (__int64)UniqueID) % ConstantFPS (__allrem), as landed 0x006CC800 / 0x007F5AE0.
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCTARGETINGAI_ATTACK
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTROUGH
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTROUGH_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTROUGH_THISEND
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_ROUGHAREA_CELL_BYTEOFFSET
#define FABLE_RETAIL_CTCMAPWHO
#define FABLE_RETAIL_CTCMAPWHO_SEARCHID
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CTHING_STATTYPEFLAGS
#define FABLE_RETAIL_C2DBOXI_RADIUS_INITIALIZERS
#define FABLE_RETAIL_CTCPERCEIVETHING
#define FABLE_RETAIL_CTCPERCEIVETHING_GETSIGHTRADIUS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_C2DBOXI_CTORS
#define FABLE_RETAIL_C2DBOXI
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_STATTYPEFLAGS
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/C2DBoxI.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CTargetingDef.h"
#include "engine/CTCTargetingAI.h"
#include "engine/CWorldMap.h"
#include "engine/CTCMapwho.h"
#include "engine/NThingMap_CThingMap.h"
#include "engine/CThingSearchTools.h"
#include "engine/CThingCompare_Nearest.h"
#define FABLE_RETAIL_TARGETINGINTERACTION_FILTERS_PASS24
#include "engine/TargetingInteractionFilters_pass24.h"
#include "engine/CFilter_Bind4.h"
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CWORLD
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CMainGameComponent.h"
#include "engine/CWorld.h"
class CThingFilter_IsUnconscious : public std::unary_function<CThing,bool> {
public:
 bool operator()(const CThing&)const;                           // 0x006A73E0
};
class CThingFilter_IsAnAlly { public:CThingFilter_IsAnAlly(const CThing& thing):Thing(const_cast<CThing*>(&thing)){} CThing* Thing;bool operator()(const CThing&)const;}; // 0x006a7a40
class CThingFilter_HasBeenDiscovered : public std::unary_function<CThing,bool> { public:bool operator()(const CThing&)const;}; // 0x006a84b0
class CAIStateGroup_MinionReactToUnconsciousPerson : public CAIStateGroupBase {
 CThingCreatureBase* FindUndiscoveredUnconsciousPerson() const;
 CThingCreatureBase* FindUnconsciousPerson() const;
};
CThingCreatureBase* CAIStateGroup_MinionReactToUnconsciousPerson::FindUndiscoveredUnconsciousPerson() const
{
 CThingCreatureBase* found=0;
 if((CWorld::GetFrame()+(__int64)GetCreature().GetUniqueID())%CMainGameComponent::GetConstantFPS()==0){
  const C3DVector& pos=GetCreature().GetPos();
  long x=(long)pos.X;
  long y=(long)pos.Y;
  C2DBoxI area(x-7,y-7,x+7,y+7);
  PeekThingSearchTools().GetPBestThingInRoughArea(area,
   GFFilter_Bind4(CThingFilter_IsAICreatureAwareOf(&GetCreature()),CThingFilter_IsUnconscious(),CThingFilter_IsAnAlly(GetCreature()),std::not1(CThingFilter_HasBeenDiscovered())),
   CThingCompare_Nearest(GetCreature().GetPos()),&found);
 }
 return found;
}
