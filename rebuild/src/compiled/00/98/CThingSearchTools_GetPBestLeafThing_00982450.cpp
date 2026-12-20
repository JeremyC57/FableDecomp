// CThingSearchTools::GetPBestLeafThing<CFilter_Bind2<std::unary_negate<CThingFilter_HasScriptedControl>,CThingFilter_AICreatureHasProperty>,
//   CThingCompare_Nearest,CThingAICreature>(filter, compare, out) const -- the nearest AI creature not under scripted control with AI property 3
// Leaf: ??$GetPBestLeafThing@V?$CFilter_Bind2@V?$unary_negate@VCThingFilter_HasScriptedControl@@@std@@VCThingFilter_AICreatureHasProperty@@@@VCThingCompare_Nearest@@VCThingAICreature@@@CThingSearchTools@@QBE_NABV?$CFilter_Bind2@V?$unary_negate@VCThingFilter_HasScriptedControl@@@std@@VCThingFilter_AICreatureHasProperty@@@@ABVCThingCompare_Nearest@@PAPAVCThingAICreature@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00982450, 135 bytes (+ int3 padding to 144), `ret 0Ch`.
// Identity: Ego_r.pdb + FableWin.pdb name (proven). Its binder CAIStateGroupBase::AIAction_FindAGuardAndYellForHelp 0x0097FEA0 emits it as
//   a pick-any COMDAT of its own.
// Shape: the shared engine/CThingSearchTools.h template body (FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF) under the binder's opt-ins and
//   includes, explicitly instantiated: pick-any, comdat_cmp IDENTICAL to the binder's copies. CThingCompare_Nearest::operator()
//   <CThingAICreature> (retail home 0x0065DA97) is declared only (FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE), so this TU emits no
//   copy of it (the /O2 copy would be NEQ).
#define FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE   // operator()<CThingAICreature> called out of line (retail 0x0065DA97); no NEQ copy in this TU
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CDEFSTRING_EQUALS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCANINCLUSION_ISALIVE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGCREATUREBASE_ATTACKEDBY
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CTHINGAICREATURE_STATGETTYPE
#define FABLE_RETAIL_CTHINGPLAYERCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETCREATURE
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEK_PROTECTED   // NF127 overlay opt-in (q5140): PeekWorld / PeekThingSearchTools protected (IBE) as Ego_r + FableWin
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER
#define FABLE_RETAIL_CAISTATEGROUPBASE_PEEKDEFINITIONMANAGER_PROTECTED   // NF34: Ego_r + FableWin IBE (protected)
#define FABLE_RETAIL_CAISTATEGROUPBASE_GOTOBED_WORLD
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FINDAGUARD_YELL
#define FABLE_RETAIL_CAIBRAIN_GETCREATURE
#define FABLE_RETAIL_CAIBRAIN_SUSPENDABLE_BASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_ADDDEFMESSAGE
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_WORLD
#define FABLE_RETAIL_PLAYER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER
#define FABLE_RETAIL_CDEFINITIONMANAGER_GETDEF_NAME_BODY
#define FABLE_RETAIL_CTHINGSEARCHTOOLS
#define FABLE_RETAIL_CTHINGSEARCHTOOLS_BESTLEAF
#define FABLE_RETAIL_STLP_REMOVE_COPY_IF
#define FABLE_RETAIL_STLP_NOT1
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_CRIMES
#define FABLE_RETAIL_CTCVILLAGE_APOLOGISE
#define FABLE_RETAIL_CTCVILLAGE_YELLFORHELP
#define FABLE_RETAIL_CTCVILLAGEMEMBER
#define FABLE_RETAIL_CTCTALK
#define FABLE_RETAIL_CTCTALK_AISPEECHTEXT
#define FABLE_RETAIL_CTCENTITYEVENTS
#define FABLE_RETAIL_CTCENTITYEVENTS_EVENTS
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO
#define FABLE_RETAIL_CTCCREATUREOPINIONOFHERO_REPORTCRIMES
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CThingAICreature.h"
#include "engine/CThingPlayerCreature.h"
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/CPlayer.h"
#include "engine/CDefPointer.h"
#include "engine/CDefString.h"
#include "engine/CDefinitionManager.h"
#include "engine/CGameDefinitionManager.h"
#include "engine/CMessageEventDef.h"
#include "engine/CMessageEventManager.h"
#include "engine/CThingSearchTools.h"
#include "engine/CFilter_Bind2.h"
#include "engine/CThingFilter_HasScriptedControl.h"
#include "engine/CThingFilter_AICreatureHasProperty.h"
#include "engine/CThingCompare_Nearest.h"
#include "engine/CTCVillageMember.h"
#include "engine/CTCVillage.h"
#include "engine/CTCTalk.h"
#include "engine/CTCEntityEvents.h"
#include "engine/NEntityEvents_CEventExpressionPerformedTo.h"
#include "engine/CExpressionDef.h"
#include "engine/EOpinionDeedType.h"
#include "engine/CTCHeroOpinionDeedLog.h"
template bool CThingSearchTools::GetPBestLeafThing<CFilter_Bind2<std::unary_negate<CThingFilter_HasScriptedControl>,CThingFilter_AICreatureHasProperty>,CThingCompare_Nearest,CThingAICreature>(const CFilter_Bind2<std::unary_negate<CThingFilter_HasScriptedControl>,CThingFilter_AICreatureHasProperty>&,const CThingCompare_Nearest&,CThingAICreature**) const;
