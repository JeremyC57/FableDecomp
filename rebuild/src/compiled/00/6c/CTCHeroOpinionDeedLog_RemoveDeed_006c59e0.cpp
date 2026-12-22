// CTCHeroOpinionDeedLog::RemoveDeed(long handle) -- find the deed by handle; when present delete the COpinionDeed and erase its map node
// Leaf: ?RemoveDeed@CTCHeroOpinionDeedLog@@QAEXJ@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C59E0, length 102 bytes (+ int3 padding), thiscall `ret 4`.
// Ego_r.pdb: `?RemoveDeed@CTCHeroOpinionDeedLog@@QAEXJ@Z`. Callers: CTCHeroOpinionDeedLog::PlayerTakenOutWeapon /
// FrameUpdate, CTCVillage::RemoveCrime, CTCTrespasser::LeavingRegion (x2), CAIStateGroup_MinionReactToCrime::IsRunnable
// and 0x006C6027 (seven call sites). The manifest label "AIState_DestroyWithPointerCleanup" is descriptive.
// Callees: map<long,COpinionDeed*>::find(const long&) @ 0x006C77E0 (STLport tree, the non-const twin of the 0x006C7830
// used by the landed GetDeedFromHandle 0x006C58F0); CBaseIntelligentPointer::~CBaseIntelligentPointer @ 0x00A01C10
// (COpinionDeed::PTarget +0x18); operator delete @ 0x00BFE9BC; _Rb_global<bool>::_Rebalance_for_erase(z, root&,
// leftmost&, rightmost&) @ 0x0042A34E (__cdecl); free @ 0x00BFEA14 (STLport node deallocate).
// Layout: OpinionDeedMap +0x0C (first member after CTCBase; retail STLport map {header, count, compare}); node
// {colour, parent +4, left +8, right +0xC, key +0x10, COpinionDeed* +0x14}; COpinionDeed (Ego_r.pdb, 0x28) has only
// PTarget (CIntelligentPointer<const CThing>, +0x18) to destroy, so its implicit destructor is that one call.
// Shape: `iterator it = find(handle); if (it != end()) { delete it->second; erase(it); }` with STLport's erase(iterator)
// inline: rebalance through the header's parent/left/right references, the node's (trivial) value destroy, the
// allocator's null-tested free, `--_M_node_count`. The iterator is the `push ecx` hidden-result slot; the key is
// passed by reference to the argument's own slot. With find only declared VC re-reads the iterator from its slot
// after the delete; the same-TU find body under auto_inline(off) is what keeps the node in edi (and the deed in ebx).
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
#define FABLE_RETAIL_STLP_TREE_ERASE
#define FABLE_RETAIL_STLP_TREE_ERASE_BODY
#include "engine/ETCInterfaceType.h"
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "fable_string.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CDefPointer.h"
#include "engine/CTCBase.h"
#include "engine/CTCHeroOpinionDeedLog.h"
#include "engine/COpinionDeed.h"

void CTCHeroOpinionDeedLog::RemoveDeed(long handle)
{
    std::map<long, COpinionDeed*>::iterator it = OpinionDeedMap.find(handle);
    if (it != OpinionDeedMap.end()) {
        delete it->second;
        OpinionDeedMap.erase(it);
    }
}
