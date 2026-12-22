// CTCHeroOpinionDeedLog::RemoveDeedStillSearchingForWitnesses(long handle) -- stamp the logged deed with the current world frame and mark it no longer searching, then drop its entry from the witness-search list
// Leaf: ?RemoveDeedStillSearchingForWitnesses@CTCHeroOpinionDeedLog@@QAEXJ@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C5920, length 115 bytes (+13 int3 padding), `ret 4`.
// Callees: STLport map<long, COpinionDeed*>::find(const long&) @ 0x006C77E0 (iterator by hidden pointer; manifest
// "BinaryTree_FindInsertPos"), GetWorldFrame @ 0x0049D870 (`__fastcall`, no arguments; manifest "GFGetPreMainMemoryUsed"),
// ~CBaseIntelligentPointer @ 0x00A01C10 (the erased entry's pointer), free @ 0x00BFEA14 (the list node).
// Shape: find() takes the address of the `handle` argument and its node is kept as a pointer local (ebx); the hit test compares the node with the header; the deed pointer is
// re-read after the frame store; the list search returns straight after the inline STLport erase (unlink, destroy, free).
// Layout: retail OpinionDeedMap +0x0c, OpinionDeedsSearchingForWitnesses +0x18 (list head; entry data at node +8: Handle +8,
// PThing +0x10); COpinionDeed: frame +0x14, still-searching flag +0x21 (descriptive names).
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DECRIMINALISE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_DEEDS
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_COMPLETE
#define FABLE_RETAIL_CTCHEROOPINIONDEEDLOG_CTOR_PASS27
#define FABLE_RETAIL_DEED_FRAME_PASS29
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_FIND_MEMBER_TEMPLATE_NOINLINE
#define FABLE_RETAIL_STLP_LIST_INSERT_DEFAULT_NOINLINE
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CTCBase.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/COpinionDeed.h"
#include "engine/CWorld.h"

void CTCHeroOpinionDeedLog::RemoveDeedStillSearchingForWitnesses(long handle)
{
    std::map<long, COpinionDeed*>::iterator it = OpinionDeedMap.find(handle);
    if (it != OpinionDeedMap.end()) {
        it->second->FrameHappened = CWorld::GetFrame();
        it->second->IsStillHappening = false;
    }
    for (std::list<CWitnessesSearchingDeed>::iterator i = OpinionDeedsSearchingForWitnesses.begin(); i != OpinionDeedsSearchingForWitnesses.end(); ++i) {
        if (i->DeedHandle == handle) {
            OpinionDeedsSearchingForWitnesses.erase(i);
            return;
        }
    }
}
