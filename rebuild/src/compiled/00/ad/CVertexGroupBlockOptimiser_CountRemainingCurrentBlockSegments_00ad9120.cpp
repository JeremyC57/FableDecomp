// CVertexGroupBlockOptimiser::CountRemainingCurrentBlockSegments() const -- how many distinct block segments the still-unused blocks of the current block belong to (1 when there is only one segment)
// Leaf: ?CountRemainingCurrentBlockSegments@CVertexGroupBlockOptimiser@@ABEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00AD9120, 0xCF bytes (+ int3 padding), thiscall, plain `ret`, unsigned long.
// Identity: Ego_r.pdb ?CountRemainingCurrentBlockSegments@CVertexGroupBlockOptimiser@@ABEKXZ (const, no argument);
// the members match the retail layout of the landed CalcCurrentBestTheoreticalResult 0x00AD9D70: RemainingBlocks
// (one byte per input block) +0x18, CurrentBlockSegmentIndices vector<long> +0x30, CurrentBlockSegmentCount +0x3C.
// No direct caller (reached through an inlined/indirect path); catalog "QuadricOptimiser_BuildGroupTree" is descriptive.
// Callees: malloc @ 0x00BFEA0E (the local set's header), set<long>::insert -> _Rb_tree::insert_unique(const long&)
// @ 0x00512DA0 (signed `setl` compare; pair<iterator,bool> through the hidden pointer), the set's node erase
// @ 0x004A9CB0 (manifest "LTextTreeWalkThrough::BuildTreeArray" is a propagation), free @ 0x00BFEA14.
// Shape: `if (CurrentBlockSegmentCount == 1) return 1;` (the 1 is loaded into eax for the compare and reused as the
// result); a local STLport set<long> (default constructor inline), a loop over the segment indices (size re-read
// every pass, the RemainingBlocks byte tested against the shared zero register) inserting each live block's
// segment; the result is the set's size, captured before the inline ~set (clear() + free(header)). STLport pair has user
// constructors, so insert_unique returns pair<iterator,bool> through a hidden pointer (a POD pair comes back in edx:eax).
// Binder port (NFB17 less, 2026-12-09; F-NFB16-3): the local set<long> is the shared stlport/fable_map.h one (was a local std model with
//   `class less`, which spelled the tree V?$less and bound insert_unique by a one-off V?$less / V?$pair line). Now it calls the canonical
//   ?insert_unique@?$_Rb_tree@JJU?$_Identity@J@std@@U?$less@J@2@...U?$pair@U?$_Rb_tree_iterator@JU?$_Nonconst_traits@J@std@@@std@@_N@2@ABJ@Z
//   (0x00512DA0) and its pick-any _M_erase is the U?$less self of 0x004A9CB0. FABLE_RETAIL_STLP_SET gives set::size(). Body unchanged.
#define FABLE_RETAIL_STLP_SET
#include "stlport/fable_map.h"

struct CLongArray {                                         // CArray<long> (retail STLport vector)
    long* _M_start;
    long* _M_finish;
    long* _M_end_of_storage;
    unsigned long size() const { return (unsigned long)(_M_finish - _M_start); }
    const long& operator[](unsigned long n) const { return *(_M_start + n); }
};

struct CByteArray {                                         // the retail RemainingBlocks (one byte per block)
    bool* _M_start;
    bool* _M_finish;
    bool* _M_end_of_storage;
    bool operator[](unsigned long n) const { return *(_M_start + n); }
};

class CVertexGroupBlockOptimiser {
public:
    unsigned char InputList_to_CurrentBlock[0x18];           // +0x00 InputList, OptimalBlockList, Blocks, CurrentBlock
    CByteArray    RemainingBlocks;                           // +0x18
    unsigned char CurrentBlockSegmentGroups[0x0C];           // +0x24
    CLongArray    CurrentBlockSegmentIndices;                // +0x30
    unsigned long CurrentBlockSegmentCount;                  // +0x3C
    private:
    unsigned long CountRemainingCurrentBlockSegments() const;
    public:
};

unsigned long CVertexGroupBlockOptimiser::CountRemainingCurrentBlockSegments() const
{
    if (CurrentBlockSegmentCount == 1)
        return 1;
    std::set<long> segments;
    for (unsigned long i = 0; i < CurrentBlockSegmentIndices.size(); ++i)
        if (RemainingBlocks[i])
            segments.insert(CurrentBlockSegmentIndices[i]);
    return segments.size();
}