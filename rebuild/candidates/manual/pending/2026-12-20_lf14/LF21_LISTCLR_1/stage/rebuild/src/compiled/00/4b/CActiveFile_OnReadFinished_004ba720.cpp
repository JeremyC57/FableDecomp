// std::_List_base<CCountedPointer<CQuestManager::CActiveQuest>, std::allocator<...> >::~_List_base() -- STLport 4.6 _list.h `~_List_base() { clear(); _M_node.deallocate(_M_node._M_data, 1); }`:
//   the out-of-line clear 0x004B9DA0, then the sentinel node freed (free 0x00BFEA14)
// Leaf: ??1?$_List_base@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@V?$allocator@V?$CCountedPointer@VCActiveQuest@CQuestManager@@@@@std@@@std@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004BA720, speed TU; unreferenced.
// Identity (LF21, LF21_LISTCLR_1; EXTRA_RULES "~list / ~_List_base twins" with the LF21 order amendment): the element type is the callee's,
//   0x004B9DA0 _List_base<CCountedPointer<CQuestManager::CActiveQuest>>::clear (this kit, bound by the landed CQuestManager callers). A twin scan over every rel32 call to it finds
//   exactly two bodies with the same bytes but the call displacements, 0x004BA720 and 0x004BAE00: lower = ~_List_base, higher = ~list (ruling;
//   caller-fixed by 0x006C2CE0 / 0x006C2D20). Best-evidence name (descriptive_names.tsv line, basis one-source:callee-list).
// Was the stand-in ?OnReadFinished@@YIXPAUCActiveFile@@@Z (group-1 collision); its call bound 0x004B9DA0 as the made-up ?BaseReadDone@@YIXPAUCActiveFileBase@@@Z, now the clear's own spelling.
#define FABLE_RETAIL_STLP_LIST_CLEAR_OUTOFLINE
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

template std::_List_base<CCountedPointer<CQuestManager::CActiveQuest>, std::allocator<CCountedPointer<CQuestManager::CActiveQuest> > >::~_List_base();
