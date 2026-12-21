// std::_List_base<CCountedPointer<CQuestManager::CActiveQuest>, std::allocator<...> >::clear() -- STLport 4.6 _list.c clear: walk head->next .. head,
//   destroy each node's CCountedPointer (inlined: count block decrement, destroy + delete at zero), free the node, then link the head to itself.
// Leaf: ?clear@?$_List_base@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@V?$allocator@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@@std@@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004B9DA0, 89 bytes, thiscall, speed TU.
// Identity (LF21, GEN3 AGENT_ROWS): the landed callers 0x004B2AD0 (CQuestManager::FailAllActiveQuests) and 0x004B4770 call this address and bind this
//   exact spelling (curbind, current sha); CQuestManager::ActiveQuests is list<CCountedPointer<CQuestManager::CActiveQuest> > (Ego_r.pdb). Every
//   CCountedPointer list clear is byte-identical whatever T (the destroy goes through the count block), so the type comes from the binders. The
//   landed precedent 0x00742290 (_List_base<CCountedPointer<CHoverAnim> >::clear) is the same body and form. Two other landed objects bind this
//   address under made-up spellings (0x004BA720 ?BaseReadDone@@YIXPAUCActiveFileBase@@@Z, 0x004BAE00 ?clear@list_T_004bae00@std@@QAEXXZ); they are
//   left as they are.
// Model: stlport/fable_containers.h's default _List_base::clear over the shared engine/CQuestManager.h (the landed 0x004BB200 opt-in set).
// Was the stand-in ?clear@CRetailList_CountedPointer@@QAEXXZ over a row-local node / CCountedPointer model (group-1 collision).
#define FABLE_RETAIL_CARRAY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCHARSTRING_CONCAT_STRING
#define FABLE_RETAIL_CCHARSTRING_LESS_INLINE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD_GAMESCRIPTINTERFACE
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_SET
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_STLP_TREE_BOUNDS_OUTOFLINE
#define FABLE_RETAIL_STLP_LIST_SIZE_DISTANCE
#define FABLE_RETAIL_CSCRIPTINFO_ACCESSORS
#define FABLE_RETAIL_CQUESTMANAGER
#define FABLE_RETAIL_CQUESTMANAGER_LOADGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVEQUEST
#define FABLE_RETAIL_CQUESTMANAGER_SAVEGAMESTATE
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEMULTIPLEQUESTS
#define FABLE_RETAIL_CQUESTMANAGER_ACTIVATEQUESTS
#define FABLE_RETAIL_CWORLDMAP
#define FABLE_RETAIL_CWORLDMAP_LOADTHINGSWITHSECTIONNAMES
#define FABLE_RETAIL_CWORLDMAP_UPDATENAVMAPS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CWorld.h"
#include "engine/CScriptInfo.h"
#include "engine/CScriptBase.h"
#include "engine/CScriptDataBase.h"
#include "engine/CMessageEventManager.h"
#include "engine/CTBaseSingleton.h"
#include "engine/CQuestManager.h"
#include "engine/CWorldMap.h"
#include "engine/CCountedPointer.h"

template void std::_List_base<CCountedPointer<CQuestManager::CActiveQuest>, std::allocator<CCountedPointer<CQuestManager::CActiveQuest> > >::clear();
