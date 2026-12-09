// std::list::erase(iterator position) -- (list<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim> >) STLport single-node erase: unlink the node, release its counted pointer (deleter and count block freed at zero), free the node and return the iterator to the following node
// Leaf: ?erase@?$list@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@V?$allocator@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@@std@@@std@@QAE?AU?$_List_iterator@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@U?$_Nonconst_traits@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@@std@@@2@U32@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008EBF30, 85 bytes (+ int3 padding), thiscall, `ret 8` (hidden iterator result +
//   the iterator by value), returns the result pointer.
// Identity (proven): std::list<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim> >::erase(iterator); evidence: its callers are NCreatureMode::CModeHoverBase::UpdateHoverAnim 0x008EA9F0 (erases the front of CModeHoverBase::AnimQueue, Ego_r.pdb list<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim> >; landed) and pop_front 0x008EBFD0 (FableWin.pdb ?pop_front@?$list@V?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@...).
// Label: the manifest's "erase" is propagated (family J110: five byte-identical counted-pointer list erases; retail has no
//   identical-code folding).
// Callees: the count block's deleter (CCPPointerInfo slot +4, __fastcall on the object), operator delete 0x00BFE9BC (the block),
//   free 0x00BFEA14 (the node allocator's deallocate).
// Shape: agent952's STLport erase (H020, 0x00660117) with CCountedPointer's destructor inline (the landed CCountedPointer
//   destructor form: test Info, decrement, at zero DeleteFunc(Data) and delete Info, then null Data and Info).
// Layout: STLport list node {next +0, prev +4, CCountedPointer<T> {Data +8, Info +0xC}}; CCPPointerInfo {RefCount, DeleteFunc,
//   Data} (Ego_r.pdb, 12 bytes).
// Header port (DEF66, 2026-12-09, PRIORITY beh71 rest): the row-local class models are replaced by engine/NCreatureMode_CModeHoverBase.h and the STLport headers.
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_ERASE_NOINLINE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CMODEBASE_VIRTUALS
#include "fable_string.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCCreatureModeManager.h"
#include "engine/EAnimUpdateMode.h"
#include "engine/NCreatureMode_CModeHoverBase.h"

typedef std::list<CCountedPointer<NCreatureMode::CModeHoverBase::CHoverAnim> > CHoverAnimQueue;
template CHoverAnimQueue::iterator CHoverAnimQueue::erase(CHoverAnimQueue::iterator);
