// CVertexGroupBlockOptimiser::Process(CVertexGroupBlockList& output, bool exhaustive) -- reset the optimiser state for the input list, seed one empty working block, run AddBlocks from block 0 and append the optimal block list to the output
// Leaf: ?Process@CVertexGroupBlockOptimiser@@QAEXAAVCVertexGroupBlockList@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ADA240, 429 bytes, `ret 8`.
// Callees: list<CVertexGroupBlock>::clear @ 0x00ADC250 (both lists), memmove @ 0x00BFEAE6 (the inlined byte-array clear),
// the byte-array _M_fill_insert @ 0x004676EF, CalcCurrentBlockSegments @ 0x00AD9B20, malloc @ 0x00BFEA0E (map header
// and list node), CArray<unsigned long> copy constructor @ 0x00535470, map copy constructor @ 0x00A96E40,
// ~CVertexGroupBlock @ 0x00A96DA0, the remaining-group count @ 0x00AD8ED0 (const, no arguments), AddBlocks(unsigned long)
// @ 0x00AD9F10, vector<CVertexGroupBlock>::_M_insert_overflow @ 0x00ADCE60 (the inlined CVertexGroupBlockList::AddBlock).
// Layout (retail, STLport containers 12 bytes, lists 4 bytes): InputList +0x00, OptimalBlockList +0x0c, Blocks +0x10,
// CurrentBlock +0x14, RemainingBlocks +0x18 (byte per block), MaxN +0x44, OptimalSize +0x48, Greedy +0x50,
// Iterations +0x54.
// The constructor 0x00AD9030, which the function expands, is taken in below; FableWin.pdb has both in lib_vertex_group_block.obj.
#include "../src/compiled/00/ad/CVertexGroupBlock_CVertexGroupBlock_00ad9030.cpp"

void CVertexGroupBlockOptimiser::Process(CVertexGroupBlockList& output, bool exhaustive)
{
    if (InputList.GetBlockCount() == 0)
        return;
    OptimalBlockList.clear();
    RemainingBlocks.clear();
    RemainingBlocks.insert(RemainingBlocks.end(), InputList.GetBlockCount(), true);
    CalcCurrentBlockSegments();
    Blocks.clear();
    Blocks.push_back(CVertexGroupBlock());
    CurrentBlock = &Blocks.front();
    OptimalSize = (CountRemainingGroups() + MaxN - 3) / (MaxN - 1);
    Greedy = !exhaustive;
    Iterations = 0;
    AddBlocks(0);
    for (std::list<CVertexGroupBlock>::const_iterator i = OptimalBlockList.begin(); i != OptimalBlockList.end(); ++i)
        output.AddBlock(*i);
}
