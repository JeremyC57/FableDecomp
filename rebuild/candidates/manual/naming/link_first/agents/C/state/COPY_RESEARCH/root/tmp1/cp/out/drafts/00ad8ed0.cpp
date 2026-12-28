// CVertexGroupBlockOptimiser::CountRemainingGroups() const -- number of groups used by the still-remaining input blocks that the current block does not already hold
// Leaf: ?CountRemainingGroups@CVertexGroupBlockOptimiser@@ABEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD8ED0, 269 bytes, thiscall, plain `ret`, returns unsigned long.
// Identity: Ego_r.pdb ?CountRemainingGroups@CVertexGroupBlockOptimiser@@ABEKXZ (private const, no argument, unsigned long).
//   Callers: CalcCurrentBestTheoreticalResultNewBlock 0x00AD8FE0 (landed, "remaining = CountRemainingGroups()") and Process
//   0x00ADA240 (landed, `OptimalSize = (CountRemainingGroups() + maxN - 3) / (maxN - 1)`); both declare it, bound QBEKXZ
//   (public) -- the PDB says private (ABEKXZ): NAME_FIXES. Catalog "_global::VertexListMarkConnected" is descriptive.
// Layout (retail, STLport sizes; Ego_r is Dinkumware): InputList.Blocks CArray<CVertexGroupBlock> +0x00 (24-byte
//   CVertexGroupBlock: Groups vector +0, GroupToIndexMap map +0xC -- the `imul 2AAAAAABh ; sar 2` divide by 24),
//   OptimalBlockList / Blocks lists +0x0C / +0x10 (4 bytes each), CurrentBlock +0x14, RemainingBlocks vector<bool> +0x18
//   (one byte per element, as retail STLport's generic vector), CurrentBlockSegmentGroups +0x24, CurrentBlockSegmentIndices
//   +0x30, CurrentBlockSegmentCount +0x3C, MaxGroupIndex +0x40, MaxN +0x44 (the landed siblings' offsets).
// Callees: std::vector<bool>::vector(unsigned int, const bool&, const allocator<bool>&) 0x00451583, free 0x00BFEA14
//   (the inline ~vector).
// Shape: a local vector<bool>(MaxGroupIndex + 1, false); the default allocator temporary and the `false` temporary share
//   one frame byte, and used._M_start stays in ebp from the ctor to the free at the end. Both need the STLport ctor and
//   _Vector_base(n, a) bodies in the TU (so VC7.1 sees that the ctor does not capture `this`) with the ctor not expanded:
//   retail calls 0x00451583 from all 12 call sites and never inlines it, while VC7.1 here expands the in-class body unless
//   it is noinline (p4-p6). With a declared-only ctor (or one calling a declared-only _Vector_base) VC7.1 must
//   assume `this` escapes and reloads _M_start after every byte store (p1-p3, p9).
//   The inner loop takes the block by reference and hoists the group count (`n`); the stores go through used[...].
//   CVertexGroupBlock::HasGroup (Ego_r ?HasGroup@CVertexGroupBlock@@QBE_NK@Z, inline; no retail out-of-line copy): its find result
//   is a NAMED const_iterator, which makes VC7.1 re-read end() (`cmp edx,[ebx+0Ch]`) instead of reusing the header register (p13 v p14).
// Model: engine/CVertexGroupBlockOptimiser.h, engine/CVertexGroupBlock.h and the shared STLport headers; was a private copy of all of
//   them in this file. The object's copies of the size homes 0x00451583, 0x00450CCC and 0x005D83B3 (map find) are size bodies.
// Inline-budget: noinline on vector<bool>(n, value, a) (FABLE_RETAIL_STRIPIFIER_BOOL_FILL_CALL_PASS33) -- retail calls 0x00451583 from
//   0x00AD8EF1; without it VC7.1 expands the constructor (267 v 269 bytes).
#define FABLE_RETAIL_STLP_TREE_CONSTFIND
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_HASGROUP_NAMED_ITERATOR
#define FABLE_RETAIL_STLP_ULONG_LONG_MFIND_SIZE_PASS28       // 0x005D83B3
#define FABLE_RETAIL_STLP_BOOL_VECTOR_SIZE_OWNERS_PASS26   // _Vector_base<bool>(n, a) 0x00450CCC
#define FABLE_RETAIL_VERTEX_BLOCK_BOOL_FILL_PASS30          // vector<bool>(n, value, a) 0x00451583
#define FABLE_RETAIL_STRIPIFIER_BOOL_FILL_CALL_PASS33
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#define FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_COUNTREMAININGGROUPS
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CVERTEXGROUPBLOCK_MEMBERS
#include "fable_compiler.h"
#include "engine/CVertexGroupBlockOptimiser.h"

unsigned long CVertexGroupBlockOptimiser::CountRemainingGroups() const
{
    std::vector<bool> used(MaxGroupIndex + 1, false);
    unsigned long i;
    for (i = 0; i < InputList.GetBlockCount(); ++i) {
        if (RemainingBlocks[i]) {
            const CVertexGroupBlock& block = InputList[i];
            unsigned long n = block.GetGroupCount();
            for (unsigned long j = 0; j < n; ++j)
                used[block.GetGroup(j)] = true;
        }
    }
    unsigned long count = 0;
    for (i = 0; i <= MaxGroupIndex; ++i) {
        if (used[i] && !CurrentBlock->HasGroup(i))
            ++count;
    }
    return count;
}
