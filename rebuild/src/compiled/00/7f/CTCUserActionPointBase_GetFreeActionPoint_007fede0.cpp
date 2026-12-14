// CTCUserActionPointBase::GetFreeActionPoint(CThing& thing, C3DVector& position, CRightHandedSet& rh, long& index) -- hand the thing a free action point: refresh the blocked list, remember the thing, then keep drawing random free points (taking each off the free list); one not known to be blocked and not blocked now is returned, a newly blocked one goes on the blocked list; false when the free list runs dry
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Naming wave 27 (family acc, DECISIONS_W26 D5): the callee UpdateBlockedActionPoints 0x007FECB0 is protected in both PDBs (IAE).
// Naming wave 26 (family vlong): the vector is STLport 4.6 std::vector<long, allocator<long> >; its grow-insert 0x00440990 is the
//   protected ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the
//   own row's spelling, c689 queue). Was CLongVector::_M_insert_overflow(..., const __true_type&, unsigned long, bool).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007FEDE0, length 348 bytes (`ret 10h`, no frame pointer; Ego_r.pdb
//   `?GetFreeActionPoint@CTCUserActionPointBase@@QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@AAJ@Z`).
// Callees: CTCUserActionPointBase::UpdateBlockedActionPoints() 0x007FECB0 (as landed); CBaseIntelligentPointer()
//   0x00A01B10, SetPItem 0x00A01B90, GetPItem 0x00A01B50, ~CBaseIntelligentPointer 0x00A01C10 (the inline
//   CIntelligentPointer<CThing> ctor / operator=, vtable 0x01238C6C); CTCBase::PeekWorld() const 0x00686A80 and the
//   world's random-seed accessor 0x0049D810 (as the landed AddWound 0x00757B30); GFROR13 0x00497890 (__fastcall, the
//   inline GFRandom LCG); memmove 0x00BFEAE6 (the inline vector<long>::erase); SGI __find<long*> 0x0050E540
//   (__fastcall, as landed); IsActionPointIndexBlocked (virtual slot 28, +0x70, as the landed UpdateBlockedActionPoints);
//   vector<long>::_M_insert_overflow 0x00440990 (the inline push_back).
// Layout: as the landed UpdateBlockedActionPoints 0x007FECB0 (retail 12-byte vectors): FreeActionPointIndexes +0x0c,
//   BlockedActionPointIndexes +0x18, PThing +0x2c.
// Shape: an empty free list returns false before anything else; the draw loop is a do-while on the free list (the
//   aligned loop head); the pick is `index = Free[GFRandom(size, seed)]` with the size read before the seed call; the
//   erase tests `finish != pos + 1` before the memmove; the blocked-list search is the external find with the end
//   pointer in a named local (edi) and the value as a named copy; the owner is a named GetPItem before the virtual call;
//   the overflow insert is a same-TU stand-in as in the landed sibling.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Same-TU body of the STLport __find<long*> instantiation 0x0050E540 (as landed). Retail compiled it in this TU, so VC7.1
//   sees that the iterator tag is never read, and the empty tag temporary may share the live value's slot.
//   Same-TU stand-in for vector<long>::_M_insert_overflow 0x00440990 (the landed STLport body, as the sibling).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/007fede0 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?GetFreeActionPoint@CTCUserActionPointBase@@QAE_NAAVCThing@@AAVC3DVector@@AAVCRightHandedSet@@AAJ@Z
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26
#define FABLE_RETAIL_VISITED_CTCUSERACTIONPOINTBASE_PASS32
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_DEREFERENCE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_SINGLE_USER_ACTION_POINTS_CREATE
#define FABLE_RETAIL_CTCUSERACTIONPOINTBASE
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#include "stlport/fable_containers.h"
#include "stlport/fable_algorithm.h"
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/GFRandom.h"
#include "engine/CTCUserActionPointBase.h"

bool CTCUserActionPointBase::GetFreeActionPoint(CThing& thing, C3DVector& position, CRightHandedSet& rh, long& index)
{
    if (FreeActionPointIndexes.empty())
        return false;
    UpdateBlockedActionPoints();
    PThing = CIntelligentPointer<CThing>(&thing);
    do {
        unsigned long count = FreeActionPointIndexes.size();
        unsigned long pick = GFRandom(count, PeekWorld().GetWorldSeed());
        index = FreeActionPointIndexes[pick];
        FreeActionPointIndexes.erase(FreeActionPointIndexes.begin() + pick);
        long value = index;
        long* last = BlockedActionPointIndexes.end();
        if (std::find(BlockedActionPointIndexes.begin(), last, value) == last) {
            CThing* owner = PThing.Get();
            if (!IsActionPointIndexBlocked(*owner, position, rh, index))
                return true;
            BlockedActionPointIndexes.push_back(index);
        }
    } while (!FreeActionPointIndexes.empty());
    return false;
}
