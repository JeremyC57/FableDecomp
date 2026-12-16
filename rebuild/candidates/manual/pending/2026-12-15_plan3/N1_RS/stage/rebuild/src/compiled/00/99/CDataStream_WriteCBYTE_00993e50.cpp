// CDataOutputStream::WriteUBYTE(unsigned char value) -- write the value's one byte through the virtual Write
// Leaf: ?WriteUBYTE@CDataOutputStream@@QAEXE@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00993E50: `mov eax,[ecx] ; push 1 ; lea edx,[esp+8] ; push edx ; call [eax+10h] ; ret 4` (15 bytes).
// Identity: Ego_r.pdb 0x00AFBE90 / FableWin.pdb 0x03082760 ?WriteUBYTE@CDataOutputStream@@QAEXE@Z, lib_data_stream.obj Release proc 16 / Debug proc 38
//   (NF380: the UBYTE / SBYTE / CBYTE writers sit at 0x00993E50 / 60 / 70 in both PDBs' object order).
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit
//   (kits N1_DIS, N1_RS), which defines it out of line as proc 16. Kit N1_RS retires the pick-any form (the anonymous-namespace inline_depth(0) helper) that
//   NF535-1 used while 0x00996BE0 emitted a pick-any copy: the unit is now the one definer, strong, as retail's TU is. Kit N1_RS moved the body from a row-local model into the unit; the spelling is unchanged.
//   Included below with no code of its own.
#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"
