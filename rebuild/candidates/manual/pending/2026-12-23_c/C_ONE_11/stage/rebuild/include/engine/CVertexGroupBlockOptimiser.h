#ifndef FABLE_ENGINE_CVERTEXGROUPBLOCKOPTIMISER_H
#define FABLE_ENGINE_CVERTEXGROUPBLOCKOPTIMISER_H
#ifdef FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#include "engine/CVertexGroupBlock.h"
#include "engine/CArray.h"

// Ego_r original member names. Retail uses 12-byte CArray/vector and 4-byte list.
class CVertexGroupBlockList {
    CArray<CVertexGroupBlock> Blocks;
#ifdef FABLE_RETAIL_CVERTEXGROUPBLOCK_INTERSECTION
public:
    // FableWin 0x034F9BE0, retail PaintCurrentBlockSegment expands this mutable index.
    CVertexGroupBlock& operator[](unsigned long i) { return Blocks[i]; }
#endif
#ifdef FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_COUNTREMAININGGROUPS
public:
    // FableWin.pdb / Ego_d.pdb names; inline in retail (0x00AD8ED0).
    unsigned long GetBlockCount() const { return Blocks.size(); }
    const CVertexGroupBlock& operator[](unsigned long i) const { return Blocks[i]; }
#endif
#ifdef FABLE_RETAIL_CVERTEXGROUPBLOCKLIST_SUBSETS
public:
    // Opt-in (rows 0x00AD9770 / 0x00AD9980): FableWin.pdb / Ego_r.pdb ?AddBlock@CVertexGroupBlockList@@QAEXABVCVertexGroupBlock@@@Z (inline in retail)
    // and ?RemoveAllSubsets@CVertexGroupBlockList@@QAEXXZ.
    void AddBlock(const CVertexGroupBlock& block) { Blocks.push_back(block); }
    void RemoveAllSubsets();                                             // 0x00AD9770
#endif
};

class CVertexGroupBlockOptimiser {
#ifdef FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_CGROUPINFO
    // B1 opt-in (kit B_TREEITER_1, row 0x00ADAE60, the map iterator's operator--): the nested CGroupInfo that Ego_r.pdb / FableWin.pdb name in
    // map<unsigned long, CVertexGroupBlockOptimiser::CGroupInfo> (class key V, pdb_class_keys.tsv). Declaration only; no layout change.
public:
#ifdef FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_CGROUPINFO_BODY
    // Nested opt-in (row 0x00ADBA40): Ego_r.pdb members and 8-byte size; FableWin 0x034FE040 ??0CGroupInfo@CVertexGroupBlockOptimiser@@QAE@XZ.
    class CGroupInfo { public: CGroupInfo() : Count(0), BlockIndex(-1) { } unsigned long Count; long BlockIndex; };
#else
    class CGroupInfo;
#endif
private:
#endif
    CVertexGroupBlockList InputList;
    std::list<CVertexGroupBlock> OptimalBlockList;
    std::list<CVertexGroupBlock> Blocks;
    CVertexGroupBlock* CurrentBlock;
    std::vector<bool> RemainingBlocks;
    std::vector<CVertexGroupBlock> CurrentBlockSegmentGroups;
    std::vector<long> CurrentBlockSegmentIndices;
    unsigned long CurrentBlockSegmentCount;
    unsigned long MaxGroupIndex;
    unsigned long MaxN;
    unsigned long OptimalSize;
    unsigned long MaxIterations;
    bool Greedy;
    unsigned long Iterations;
    bool Debug;

#ifdef FABLE_RETAIL_CVERTEXGROUPBLOCK_INTERSECTION
    // FableWin and Ego_r; sole physical intersection caller at 0x00AD9380.
    void PaintCurrentBlockSegment(unsigned long index);
public:
    // FableWin 0x034F9F10, shared public entry for the optimiser.
    void Process(CVertexGroupBlockList& blocks, bool greedy);
private:
#endif
#ifdef FABLE_RETAIL_CVERTEXGROUPBLOCKLIST_SUBSETS
public:
    // Same opt-in: Ego_r.pdb / FableWin.pdb ?ReorderInput@CVertexGroupBlockOptimiser@@QAEXABVCVertexGroupBlockList@@@Z.
    void ReorderInput(const CVertexGroupBlockList& solution);            // 0x00AD9980
private:
#endif
#ifdef FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_ADDBLOCKS_ONE
    // Opt-in (row 0x00ADA240): both PDBs ?AddBlocks@CVertexGroupBlockOptimiser@@AAEXK@Z. Declaration only.
    void AddBlocks(unsigned long start);                                 // 0x00AD9F10
#endif
    void CalcCurrentBlockSegments();
    unsigned long CalcMinimumBlocks(const CArray<unsigned long>&, unsigned long&, CArray<bool>&,
                                    unsigned long, unsigned long);
    unsigned long CalcCurrentBestTheoreticalResult();
#ifdef FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_COUNTREMAININGGROUPS
    // Opt-in (row 0x00AD8ED0): Ego_r.pdb ?CountRemainingGroups@CVertexGroupBlockOptimiser@@ABEKXZ.
    unsigned long CountRemainingGroups() const;
#endif
};
#endif // FABLE_RETAIL_CVERTEXGROUPBLOCKOPTIMISER_PASS30
#endif
