// CVertexStreamFormat::GetDataTypeSize(EVertexStreamDataType type) -- byte size of one vertex-stream element of the given data type (0 for an unknown type)
// Leaf: ?GetDataTypeSize@CVertexStreamFormat@@SIKW4EVertexStreamDataType@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00AB3740, length 108 bytes (51 code + 1 nop + the 14-entry jump table)
//   (+4 int3), static __fastcall (type in ecx), plain `ret`.
// Identity: Ego_r.pdb `?GetDataTypeSize@CVertexStreamFormat@@SIKW4EVertexStreamDataType@@@Z` (static, __fastcall,
//   unsigned long); callers CVertexStreamFormat::CalculateVertexSize (0x00AB37D5) and the vertex stream converter
//   (0x00AC4E73 / 0x00AC4E84). The manifest's "GetDataTypeSize" leaf is right.
// Table (verified entry by entry against retail 0x00AB3774, relocation masking cannot check it):
//   0 -> 4, 1 -> 8, 2 -> 12, 3 -> 16, 4 -> 4, 5 -> 4, 6 -> 8, 7 -> 4, 8 -> 2, 9 -> 4, 10 -> 6, 11 -> 8, 12 -> 4, 13 -> 4;
//   anything above 13 -> 0. The enumerator names are those of Ego_d.pdb (engine/CVertexStreamFormat.h).
// Shape: one dense switch with one `return` per enumerator, the enumerators in groups of equal size: 4, 8, 12, 16, 2, 6. VC7.1 joins the equal
//   returns and keeps a direct 14-entry jump table, blocks in the order 4, 8, 12, 16, 2, 6, default. Case labels that share one return give
//   a byte index table and a 7-entry jump table instead.
#include "../src/compiled/00/ab/CVertexStreamFormat_CalculateVertexSize_00ab37b0.cpp"
