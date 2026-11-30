// CCombatManager::PickBestSequenceFromIndexList(const std::vector<long>&) -- a world-random pick: index = (rand % (count * 100)) / 100
// Leaf: ?PickBestSequenceFromIndexList@CCombatManager@@ABEJABV?$vector@JV?$allocator@J@std@@@std@@@Z
// Naming (NF540, 2026-11-30; NF533-1): Ego_r.pdb / FableWin.pdb ?PickBestSequenceFromIndexList@CCombatManager@@ABEJABV?$vector@JV?$allocator@J@std@@
//   @std@@@Z (private, const, std::vector<long>), the spelling the landed 0x006EAE20 binds here; engine/CCombatManager.h declares it so
//   (`private: long PickBestSequenceFromIndexList(const std::vector<long>&) const;`). The row-local model is respelled: the local
//   CLongVector stand-in becomes the shared STLport std::vector<long> (stlport/fable_containers.h), the member private and const. Was
//   ?PickBestSequenceFromIndexList@CCombatManager@@QAEJABUCLongVector@@@Z.
// Pick-any (NF540; the NF535-1 / NF537-3 form): the landed 0x006EAE20 (GetBestSequenceIndexAttackerOnDefender, its TU-mate) defines this
//   member FABLE_FORCEINLINE on engine/CCombatManager.h and emits a pick-any copy that reads EQ at 0x006E8730; a strong self here adds a
//   link duplicate (evidence/link/unit2_with_006eae20.txt, run 1). The row defines it `inline` and emits it with the internal use below,
//   so the copies are one symbol at link. That retail compiled it inline is not proven (DEBT).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E8730, length 85 bytes (+ int3 padding).
// Callees: CWorld::GetPRandomSeed @ 0x0049D810 (`[world+8] + 1613Ch`; the manifest's "CVertexBufferWin32::DoSizeof"
// is a propagated label) on the world at +0x20 (Ego_r.pdb has World at +0x28 in its build; local model), GFROR13
// @ 0x00497890 (__fastcall; one inlined step of the world random generator, as in the landed 0x0092C440).
// Shape: the world is loaded first (`mov ecx,[ecx+20h]`), the count (`(last-first) >> 2`) is formed in esi and
// scaled by 100 after the seed call; the range helper is `range ? seed % range : 0` (`xor edx,edx ; test ;
// je ; div`), then the signed /100 (`imul 51EB851Fh ; sar 5 ; shr 1Fh ; add`) indexes the vector.
#include "stlport/fable_containers.h"

long __fastcall GFROR13(unsigned long);   // 0x00497890

inline unsigned long WorldRandomRange(unsigned long& seed, unsigned long range)
{
    seed = seed * 0x24A1 + 0x24DF;
    seed = GFROR13(seed);
    if (range == 0)
        return 0;
    return seed % range;
}

class CWorld { public:
    unsigned long* GetWorldSeed() const;   // 0x0049D810 (Ego_r.pdb ?GetWorldSeed@CWorld@@QBEPAKXZ)
};
struct CWorld_Calls {              // engine/CWorld.h exists but is not used: only its GetPRandomSeed call is used
};

class CCombatManager;
namespace { class CCombatManagerEmit { public: static long Use(const CCombatManager& manager, const std::vector<long>& indices); }; }
class CCombatManager { public:
    unsigned char _pad[0x20];
    CWorld_Calls* World;                              // +0x20
    friend class CCombatManagerEmit;
private:
    long PickBestSequenceFromIndexList(const std::vector<long>& indices) const;
};

inline long CCombatManager::PickBestSequenceFromIndexList(const std::vector<long>& indices) const
{
    long count = indices.size();
    unsigned long* seed = ((CWorld*)World)->GetWorldSeed();      // named: the seed call precedes `imul esi,100`
    long pick = WorldRandomRange(*seed, count * 100);
    return indices[pick / 100];
}

namespace {
// Fidelity: scaffolding, not retail: makes VC7.1 emit the inline private member (the row's leaf) as a pick-any COMDAT; internal to this TU
//   (a friend of the row-local model, which changes no layout or mangling), never called.
#pragma inline_depth(0)
long CCombatManagerEmit::Use(const CCombatManager& manager, const std::vector<long>& indices)
{
    return manager.PickBestSequenceFromIndexList(indices);
}
#pragma inline_depth()
}
