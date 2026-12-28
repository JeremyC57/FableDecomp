// CTCOpinionSource::PushNewSourceDef(long defIndex) -- set the source up from the def, then push its index on DefStack
// retail keeps it in the parameter slot (both lea point at the argument). push_back is the const& form of stlport/fable_containers.h.
// Leaf: PushNewSourceDef
// Naming wave 26 (family vlong): the vector is STLport 4.6 std::vector<long, allocator<long> >; its grow-insert 0x00440990 is the
//   protected ?_M_insert_overflow@?$vector@JV?$allocator@J@std@@@std@@IAEXPAJABJABU__true_type@2@I_N@Z (size_type unsigned int; the
//   own row's spelling, c689 queue). Was CRetailVector_long::InsertGrow(..., const SScalarTag&, unsigned long, bool).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x007714B0, length 87 bytes (+9 int3). Manifest label
// "CTCCreatureGroupTag::DeactivateMember" is propagated: the body sits between CTCOpinionSource::SetupFromDef
// (0x007713C0) and AppliesToWitness (0x00771540); its callers are the by-name PushNewSourceDef(const CCharString&)
// @ 0x00771620 (def index looked up through CDefinitionManager::GetDefGlobalIndexFromName) and 0x0070089F. The pop
// twin is 0x00771510 (DefStack.pop_back + SetupFromDef(back)). The (long) overload name is inferred from those callers.
// Callees: CTCOpinionSource::SetupFromDef(long) @ 0x007713C0, the retail vector<long> reallocating insert @ 0x00440990.
// Shape: DefStack (+0x0c, PDB name) is the 12-byte retail vector {first, last, end}; push_back is inlined: placement
// store at `last` (null-tested) and `++last`, else the insert with the empty tag temporary homed in the argument's own
// slot (both `lea` push the parameter's address).
// The one push_back calls vector<long>::_M_insert_overflow 0x00440990 with its STLport body in sight (no inline control needed).
#define FABLE_RETAIL_STLP_VECTOR_LONG_PUSHBACK_OWNER_PASS26   // 0x00485FF3
#include "stlport/fable_containers.h"

class CThing;

class CTCOpinionSource { public:
    void* __vftable;                        // +0x00 (CTCBase)
    CThing* ParentThing;                    // +0x04
    bool ToBeRemoved;                       // +0x08
    bool IsInGlobalUpdateTCs;               // +0x09
    std::vector<long> DefStack;            // +0x0c
    bool SetupFromDef(long defIndex);       // 0x007713C0
    bool PushNewSourceDef(long defIndex);
};

bool CTCOpinionSource::PushNewSourceDef(long defIndex)
{
    if (SetupFromDef(defIndex)) {
        DefStack.push_back(defIndex);
        return true;
    }
    return false;
}