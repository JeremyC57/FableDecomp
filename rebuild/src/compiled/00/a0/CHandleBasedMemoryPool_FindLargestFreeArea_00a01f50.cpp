// Leaf: ?FindLargestFreeArea@CHandleBasedMemoryPool@@AAEPAVCHeader@1@XZ
// CHandleBasedMemoryPool::FindLargestFreeArea() -- the free area whose size is exactly LargestFreeArea, searched in its size bucket (size >> 9, capped at 255); null when none
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A01F50, 47 bytes (+ int3 padding), thiscall, plain `ret`.
// Option S unit (NF549, 2026-11-30; ruling NF547-1): this function's one body lives in its retail TU-mate's row 0x00A02DF0
//   (CHandleBasedMemoryPool::PartialDefragment, the strong definer of the unit), included below with no code of its own, as the EH
//   funclet and the nf376 0x00B80F90 / 0x00B80FE0 rows include their owner; that object's ?FindLargestFreeArea copy grades against this
//   address. Before the unit this row defined the stand-in ?FindLargestFreeArea@CHandleBasedMemoryPool_Methods@@QAEPAUCHeader@@XZ on a
//   row-local CHeader (a second body beside the owner's strong PDB-spelled copy). Ego_r.pdb / FableWin.pdb
//   ?FindLargestFreeArea@CHandleBasedMemoryPool@@AAEPAVCHeader@1@XZ (private; the nested CHandleBasedMemoryPool::CHeader).
#include "../src/compiled/00/a0/CHandleBasedMemoryPool_PartialDefragment_00a02df0.cpp"
