// CTCHeroReceiveItems::SetItemAsPickedUp(long item) -- remember an item as picked up: append it to the picked-up list unless it is already there
// Naming wave 26 (family vlong): std::vector takes STLport's allocator<_Tp> parameter and its grow-insert 0x00440990 is the protected
//   ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the own
//   row's spelling, c689 queue). Was the public vector<long> member without the allocator.
// Retail: Fable.exe (TLC, VC7.1) @ 0x007CB850, 90 bytes (+6 int3), thiscall `ret 4`.
// Identity: Ego_r.pdb name set ?SetItemAsPickedUp@CTCHeroReceiveItems@@QAEXJ@Z (donor 0x007C8F10); both callers are in
//   CThingPlayerCreature::OnCollisionWithObject (0x006ACCF6, 0x006ACEC4). The catalog label "std_vector_Insert" is
//   descriptive.
// Callees: STLport find(first, last, const long&, const random_access_iterator_tag&) @ 0x0050E540 (__fastcall: first
//   in ecx, last in edx), vector<long>::_M_insert_overflow(pointer, const long&, const __true_type&, size_type, bool)
//   @ 0x00440990.
// Layout: retail CTCHeroReceiveItems PickedUpItems (STLport vector<long>, 12 bytes) +0x10 (the landed GiveItems model).
// Shape: `if (find(begin(), end(), item) == end()) push_back(item);` with the inline 3-argument find building the
//   iterator tag and STLport push_back (placement-new null test, the finish pointer re-read after the store). Both
//   empty tags are homed on the live `item` argument slot: VC7.1 does that only when the callees have same-TU noinline
//   bodies that read the value and leave the tag unnamed (stand-ins below; only the target row is graded).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007cb850 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
// Leaf: ?SetItemAsPickedUp@CTCHeroReceiveItems@@QAEXJ@Z
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCHERORECEIVEITEMS_PICKEDUP
#define FABLE_RETAIL_CTCHERORECEIVEITEMS_PICKEDUPITEMS
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "engine/CTCHeroReceiveItems.h"
#include "stlport/fable_algorithm.h"

void CTCHeroReceiveItems::SetItemAsPickedUp(long item)
{
    if (std::find(PickedUpItems.begin(), PickedUpItems.end(), item)==PickedUpItems.end())
        PickedUpItems.push_back(item);
}
